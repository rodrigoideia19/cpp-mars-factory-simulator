//
// Created by rodri on 24/10/2026.
//

#include "posicao.h"
#include <sstream>

Posicao::Posicao()
    : tipoTerreno(' '), quantidade(0) {
}

Posicao::Posicao(char tipo, int qtd)
    : tipoTerreno(' '), quantidade(0) {
    defineTerreno(tipo, qtd);
}

void Posicao::defineTerreno(char tipo, int qtd) {
    if (tipo == '#' || tipo == '%' || tipo == '$' || tipo == '~') {
        tipoTerreno = tipo;
        quantidade = (tipo == '#') ? 0 : (qtd > 0 ? qtd : 0);
    } else {
        tipoTerreno = ' ';
        quantidade = 0;
    }

    if (isDeposito() && quantidade == 0) {
        tipoTerreno = ' ';
    }
}

bool Posicao::retiraMateriaPrima(int qtd) {
    if (!isDeposito() || qtd <= 0 || quantidade <= 0) {
        return false;
    }

    if (quantidade >= qtd) {
        quantidade -= qtd;
    } else {
        quantidade = 0;
    }

    if (quantidade == 0) {
        tipoTerreno = ' ';
    }

    return true;
}

bool Posicao::isDeposito() const {
    return tipoTerreno == '%' || tipoTerreno == '$' || tipoTerreno == '~';
}

char Posicao::getCaracter() const {
    return tipoTerreno;
}

std::string Posicao::obtemDescricao() const {
    std::ostringstream oss;

    if (isCratera()) {
        oss << "Cratera (intransponivel)";
    } else if (tipoTerreno == '%') {
        oss << "Deposito de Ferro (" << quantidade << " unidades)";
    } else if (tipoTerreno == '$') {
        oss << "Deposito de Silicio (" << quantidade << " unidades)";
    } else if (tipoTerreno == '~') {
        oss << "Deposito de Gelo (" << quantidade << " unidades)";
    } else {
        oss << "Solo livre";
    }

    return oss.str();
}