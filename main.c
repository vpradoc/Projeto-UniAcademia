#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sqlite3.h"

#define MAX_ALUNOS 50

typedef struct {
    int id;
    char nome[50];
    char plano[20];
} Aluno;

char *exercicios[] = {
    "Supino reto",
    "Agachamento",
    "Rosca direta",
    "Tríceps corda",
    "Puxada frontal",
    "Leg press",
    "Desenvolvimento militar",
    "Abdominal"
};

void cadastrarAluno(Aluno alunos[], int *total) {
    if (*total >= MAX_ALUNOS) {
        printf("\nLimite de alunos atingido!\n");
        return;
    }

    Aluno novo;
    novo.id = *total + 1;

    printf("\nDigite o nome do aluno: ");
    fflush(stdin);
    fgets(novo.nome, 50, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    printf("Plano (BASICO / PREMIUM / VIP): ");
    fflush(stdin);
    fgets(novo.plano, 20, stdin);
    novo.plano[strcspn(novo.plano, "\n")] = '\0';

    alunos[*total] = novo;
salvarAlunoNoBanco(novo);
    (*total)++;

    printf("\nAluno cadastrado com sucesso! ID: %d\n", novo.id);
}

void listarAlunos(Aluno alunos[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado!\n");
        return;
    }

    printf("\n=============== LISTA DE ALUNOS ===============\n");
    int i; for (i = 0; i < total; i++) {
        printf("ID: %d | Nome: %s | Plano: %s\n", alunos[i].id, alunos[i].nome, alunos[i].plano);
    }
}

void gerarTreino() {
    srand(time(NULL));
    printf("\n=============== TREINO GERADO ===============\n");

    int i; for (i = 0; i < 5; i++) {
        int aleatorio = rand() % 8;
        printf("Exercício %d: %s\n", i + 1, exercicios[aleatorio]);
    }
}

void salvarAlunoNoBanco(Aluno aluno) {
    sqlite3 *db;
    char *erro = NULL;

    if (sqlite3_open("academia.db", &db) != SQLITE_OK) {
        printf("Erro ao abrir banco SQLite!");
        return;
    }

    const char *sqlCriarTabela = "CREATE TABLE IF NOT EXISTS alunos (id INTEGER, nome TEXT, plano TEXT);";
    sqlite3_exec(db, sqlCriarTabela, 0, 0, &erro);

    char sqlInserir[200];
    snprintf(sqlInserir, sizeof(sqlInserir),
             "INSERT INTO alunos VALUES (%d, '%s', '%s');",
             aluno.id, aluno.nome, aluno.plano);

    if (sqlite3_exec(db, sqlInserir, 0, 0, &erro) != SQLITE_OK) {
        printf("Erro ao inserir no banco!");
    } else {
        printf("Dados salvos no SQLite com sucesso!");
    }

    sqlite3_close(db);
}

int main() {
    Aluno alunos[MAX_ALUNOS];
    int totalAlunos = 0;
    int opcao;

    do {
        printf("\n=============== UniAcademia ===============\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Listar alunos\n");
        printf("3 - Gerar treino aleatorio\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); 

        switch(opcao) {
            case 1:
                cadastrarAluno(alunos, &totalAlunos);
                break;
            case 2:
                listarAlunos(alunos, totalAlunos);
                break;
            case 3:
                gerarTreino();
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

