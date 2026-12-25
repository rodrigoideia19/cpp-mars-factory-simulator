//
// Created by rodri on 24/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_POSICAO_H
#define TRABALHOPRATICOPOO2627_POSICAO_H

#include <string>

class Posicao {
public:
    Posicao();

    Posicao(char tipo, int qtd = 0);

    void defineTerreno(char tipo, int qtd = 0);
    bool retiraMateriaPrima(int qtd);

    char getCaracter() const;
    int getQuantidade() const { return quantidade; }
    char getTipoTerreno() const { return tipoTerreno; }

    bool isSolo() const { return tipoTerreno == ' '; }
    bool isCratera() const { return tipoTerreno == '#'; }
    bool isDeposito() const;

    std::string obtemDescricao() const;

private:
    char tipoTerreno;
    int quantidade;
};
#endif //TRABALHOPRATICOPOO2627_POSICAO_H