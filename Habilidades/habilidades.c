#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "habilidades.h"

#define MIN_DANO 1
#define MAX_DANO 100
#define ADD_DANO 20
#define SUB_DANO 20
#define MULTIPLICADOR 2
#define DIVISOR 2

int retornaDano(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int habilidade1() {
    int (*ptrRecebeDano)(int, int) = retornaDano;
    int numeroRecebido = ptrRecebeDano(MIN_DANO, MAX_DANO);

    if(numeroRecebido % 2 == 0) {
        if(numeroRecebido < 50) {
            return numeroRecebido * MULTIPLICADOR;
        }else {
            return numeroRecebido + ADD_DANO;
        }
    }
    
    if(numeroRecebido < 50) {
        return numeroRecebido - SUB_DANO;
    }else {
        return numeroRecebido / DIVISOR;
    }

}

int habilidade2() {
    return 10;
}

int habilidade3() {
    int (*ptrRecebeDano)(int, int) = retornaDano;
    int numeroRecebido = ptrRecebeDano(MIN_DANO, MAX_DANO);

    if(numeroRecebido % 10 == 0) {
        return 500;
    }else {
        return 20;
    }
}

int redirecionaHabilidade(int id_habilidade) {
    int (*ptrRedireciona[])() = {habilidade1, habilidade2, habilidade3};
    switch(id_habilidade) {
        case 0: 
            return ptrRedireciona[0]();
            break;
        case 1:
            return ptrRedireciona[1]();
            break;
        case 2:
            return ptrRedireciona[2]();
            break;
    }
}