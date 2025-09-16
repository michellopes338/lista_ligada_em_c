#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAXIMO_DA_DESCRICAO 100

enum StatusDaTarefa {
    CONCLUIDO = 0,
    PENDENTE = 1,
};

struct Tarefa {
    int identificador;
    enum StatusDaTarefa status;
    char descricao[TAMANHO_MAXIMO_DA_DESCRICAO];
};

struct Noh {
    struct Tarefa tarefa;
    struct Noh* proximo;
};

struct Tarefa CriaNovaTarefa(char descricao[]) {
    static int identificador = 0;

    struct Tarefa novaTarefa;

    novaTarefa.identificador = identificador;
    strcpy(novaTarefa.descricao, descricao);
    novaTarefa.status = PENDENTE;

    identificador++;
    return novaTarefa;
}

struct Noh* criaNovoNoh(struct Tarefa tarefa) {
    struct Noh* novoNoh = (struct Noh*)malloc(sizeof(struct Noh));

    novoNoh->tarefa = tarefa;
    novoNoh->proximo = NULL;

    return novoNoh;
}

void insereNoFim(struct Noh** cabeca, struct Tarefa tarefa) {
    struct Noh* novoNoh = criaNovoNoh(tarefa);

    // Checa se a lista está vazia
    if (*cabeca == NULL) {
        *cabeca = novoNoh;
        return;
    }

    // Itera até o fim da lista
    struct Noh* copiaTemporaria = *cabeca;
    while (copiaTemporaria->proximo) {
        copiaTemporaria = copiaTemporaria->proximo;
    }

    copiaTemporaria->proximo = novoNoh;
}

const char* statusParaString(enum StatusDaTarefa status) {
    switch (status) {
        case CONCLUIDO: return "Concluido";
        case PENDENTE: return "Pendente";
        default: return "Erro ao exibir status";
    }
}

void print(struct Noh* cabeca, enum StatusDaTarefa filtro) {
    struct Noh* copiaTemporaria = cabeca;

    while (copiaTemporaria) {
        if (filtro != -1 && copiaTemporaria->tarefa.status != filtro) {
            copiaTemporaria = copiaTemporaria->proximo;
            continue;
        }
        printf("*********************************\n");
        printf("Id da tarefa: %d\n", copiaTemporaria->tarefa.identificador);
        printf("Descricao da tarefa: %s\n", copiaTemporaria->tarefa.descricao);
        printf("Erro ao exibir %s\n", statusParaString(copiaTemporaria->tarefa.status));
        printf("*********************************\n");

        copiaTemporaria = copiaTemporaria->proximo;
    }
}

void printAll(struct Noh* cabeca) {
    print(cabeca, -1);
}

void printPendente(struct Noh* cabeca) {
    print(cabeca, PENDENTE);
}

void printConcluido(struct Noh* cabeca) {
    print(cabeca, CONCLUIDO);
}

struct Noh* pegaNohPorIdentificador(struct Noh* cabeca, int identificador) {
    if (cabeca == NULL) {
        printf("A lista está vazia!\n");
        return NULL;
    }

    struct Noh* copiaTemporaria = cabeca;

    while (copiaTemporaria && copiaTemporaria->tarefa.identificador != identificador) {
        copiaTemporaria = copiaTemporaria->proximo;
    }

    if (!copiaTemporaria) {
        return NULL;
    }

    return copiaTemporaria;
}

void editaStatus(struct Noh* cabeca, int identificador, enum StatusDaTarefa novoStatus) {
    if (cabeca == NULL) {
        printf("A lista está vazia!\n");
        return;
    }

    struct Noh* copiaTemporaria = cabeca;

    while (copiaTemporaria && copiaTemporaria->tarefa.identificador != identificador) {
        copiaTemporaria = copiaTemporaria->proximo;
    }

    if (!copiaTemporaria) {
        printf("Item fora do alcance\n");
        return;
    }

    copiaTemporaria->tarefa.status = novoStatus;
}

void removeTarefa(struct Noh** cabeca, int identificador) {
    if (*cabeca == NULL) {
        printf("A lista está vazia!\n");
        return;
    }

    struct Noh* copiaTemporaria = *cabeca;

    if (identificador == 0) {
        *cabeca = copiaTemporaria->proximo;
        free(copiaTemporaria);
        return;
    }

    while (copiaTemporaria && copiaTemporaria->tarefa.identificador != identificador -1) {
        copiaTemporaria = copiaTemporaria->proximo;
    }

    if (copiaTemporaria == NULL || copiaTemporaria->proximo == NULL) {
        printf("Item fora do alcance\n");
        return;
    }

    struct Noh* oProximoDoQueSeraApagado = copiaTemporaria->proximo->proximo;
    free(copiaTemporaria->proximo);
    copiaTemporaria->proximo = oProximoDoQueSeraApagado;
}


// TESTES

void testeRemocaoEmListaVazia(struct Noh** cabeca) {
    removeTarefa(cabeca, 0); // Deve ser impresso "A lista está vazia!" na tela do usuario
}

void testeRemocaoDeItemForaDaLista(struct Noh** cabeca) {
    removeTarefa(cabeca, 10); // Deve ser impresso "Item fora do alcance" na tela do usuario
}

void testeEdicaoEmListaVazia(struct Noh** cabeca) {
    editaStatus(*cabeca, 0, CONCLUIDO); // Deve ser impresso "A lista está vazia!" na tela do usuario"
}

void testeEdicaoDeItemForaDaLista(struct Noh** cabeca) {
    editaStatus(*cabeca, 10, CONCLUIDO);
}

void testeInsercaoNaLista(struct Noh** cabeca) {
    struct Tarefa tarefa1 = CriaNovaTarefa("carrinho");
    struct Tarefa tarefa2 = CriaNovaTarefa("carinho");
    struct Tarefa tarefa3 = CriaNovaTarefa("cachorrinho");
    struct Tarefa tarefa4 = CriaNovaTarefa("caro de pequeno porte");

    insereNoFim(cabeca, tarefa1);
    insereNoFim(cabeca, tarefa2);
    insereNoFim(cabeca, tarefa3);
    insereNoFim(cabeca, tarefa4);

    printAll(*cabeca);
}

void testeEditaItemNaLista(struct Noh** cabeca) {
    editaStatus(*cabeca, 0, CONCLUIDO);
    printConcluido(*cabeca);
}

void testeRemoveItemNaLista(struct Noh** cabeca) {
    removeTarefa(cabeca, 1);
    printAll(*cabeca);
}

int main(void) {
    struct Noh* cabeca = NULL;

    testeRemocaoEmListaVazia(&cabeca); // Deve imprimir "A lista está vazia!"
    testeEdicaoEmListaVazia(&cabeca); //  Deve imprimir "A lista está vazia!"

    // testeInsercaoNaLista(&cabeca);
    // testeEditaItemNaLista(&cabeca);
    // testeRemoveItemNaLista(&cabeca);
    //
    // testeRemocaoDeItemForaDaLista(&cabeca);
    // testeEdicaoDeItemForaDaLista(&cabeca);

    return 0;
}