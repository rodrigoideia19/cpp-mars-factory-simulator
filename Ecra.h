//
// Created by rodri on 24/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_ECRA_H
#define TRABALHOPRATICOPOO2627_ECRA_H

#include <string>
#include "Settings.h"

class Ecra {

public:
    Ecra(int nLin = Settings::ecra_max_linhas, int nCol = Settings::ecra_max_colunas);

    void limpa();

    void posiciona(int lin, int col);

    void escreve(char c);
    void escreve(int lin, int col, char c);
    void escreve(const std::string & texto);
    void escreve(int lin, int col, const std::string & texto);

    void desenhaMoldura(int lin, int col, int altura, int largura);

    std::string obtemComoString() const;
    void mostra() const;

    int getNumLinhas() const { return numLinhas; }
    int getNumColunas() const { return numColunas; }

private:
    char buffer[Settings::ecra_max_linhas][Settings::ecra_max_colunas];

    int numLinhas;
    int numColunas;

    int cursorLin;
    int cursorCol;
};

#endif //TRABALHOPRATICOPOO2627_ECRA_H