//
// Created by rodri on 24/10/2026.
//

#include "Ecra.h"
#include <iostream>
#include <sstream>

Ecra::Ecra(int nLin, int nCol)
    : numLinhas(nLin), numColunas(nCol), cursorLin(0), cursorCol(0) {

    if (numLinhas <= 0 || numLinhas > Settings::ecra_max_linhas) {
        numLinhas = Settings::ecra_max_linhas;
    }
    if (numColunas <= 0 || numColunas > Settings::ecra_max_colunas) {
        numColunas = Settings::ecra_max_colunas;
    }

    limpa();
}

void Ecra::limpa() {
    for (int l = 0; l < Settings::ecra_max_linhas; ++l) {
        for (int c = 0; c < Settings::ecra_max_colunas; ++c) {
            buffer[l][c] = ' ';
        }
    }
    cursorLin = 0;
    cursorCol = 0;
}

void Ecra::posiciona(int lin, int col) {
    cursorLin = lin;
    cursorCol = col;
}

void Ecra::escreve(char c) {

    if (cursorLin >= 0 && cursorLin < numLinhas && cursorCol >= 0 && cursorCol < numColunas) {
        buffer[cursorLin][cursorCol] = c;
    }

    ++cursorCol;
}

void Ecra::escreve(int lin, int col, char c) {
    posiciona(lin, col);
    escreve(c);
}

void Ecra::escreve(const std::string & texto) {
    int colInicial = cursorCol;
    for (char c : texto) {
        if (c == '\n') {
            ++cursorLin;
            cursorCol = colInicial;
        } else {
            escreve(c);
        }
    }
}

void Ecra::escreve(int lin, int col, const std::string & texto) {
    posiciona(lin, col);
    escreve(texto);
}

void Ecra::desenhaMoldura(int lin, int col, int altura, int largura) {
    if (altura < 2 || largura < 2) {
        return;
    }

    int linFim = lin + altura - 1;
    int colFim = col + largura - 1;

    escreve(lin, col, '+');
    escreve(lin, colFim, '+');
    escreve(linFim, col, '+');
    escreve(linFim, colFim, '+');

    for (int c = col + 1; c < colFim; ++c) {
        escreve(lin, c, '-');
        escreve(linFim, c, '-');
    }

    for (int l = lin + 1; l < linFim; ++l) {
        escreve(l, col, '|');
        escreve(l, colFim, '|');
    }
}

std::string Ecra::obtemComoString() const {
    std::ostringstream oss;
    for (int l = 0; l < numLinhas; ++l) {
        for (int c = 0; c < numColunas; ++c) {
            oss << buffer[l][c];
        }
        oss << '\n';
    }
    return oss.str();
}

void Ecra::mostra() const {
    std::cout << obtemComoString();
}