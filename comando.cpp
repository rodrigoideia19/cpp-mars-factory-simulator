//
// Created by rodri on 31/10/2026.
//

#include "comando.h"

bool Comando::temExtra(std::istringstream & args) const {
    std::string extra;
    return static_cast<bool>(args >> extra);
}

bool Comando::extraiInteiroEstrito(const std::string & texto, int & valor) const {
    std::istringstream iss(texto);
    char lixo;
    if (!(iss >> valor)) {
        return false;
    }
    if (iss >> lixo) {
        return false;
    }
    return true;
}

bool Comando::formatoPosicaoValido(const std::string & lc) const {
    if (lc.length() != 2) {
        return false;
    }
    return (lc[0] >= 'a' && lc[0] <= 'z' && lc[1] >= 'a' && lc[1] <= 'z');
}

bool Comando::direcaoValida(const std::string & texto, char & dir) const {
    if (texto.length() != 1) {
        return false;
    }
    char c = texto[0];
    if (c == 'c' || c == 'b' || c == 'e' || c == 'd') {
        dir = c;
        return true;
    }
    return false;
}

bool Comando::tipoMaquinaValido(const std::string & texto, char & tipo) const {
    if (texto.length() != 1) {
        return false;
    }
    char c = texto[0];
    if (c == 'p' || c == 't' || c == 'r' || c == 'o' || c == 's' || c == 'l') {
        tipo = c;
        return true;
    }
    return false;
}