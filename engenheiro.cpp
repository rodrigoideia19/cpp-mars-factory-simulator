//
// Created by rodri on 31/10/2026.
//

#include "engenheiro.h"
#include "maquina.h"
#include <sstream>

int Engenheiro::proximoId = 1;

Engenheiro::Engenheiro(const std::string & nome)
    : id(proximoId++), nome(nome), maquinaAssociada(nullptr) {}

void Engenheiro::atribuiAMaquina(Maquina* m) {
    maquinaAssociada = m;
}

void Engenheiro::desassocia() {
    maquinaAssociada = nullptr;
}

std::string Engenheiro::obtemDescricao() const {
    std::ostringstream oss;
    oss << "Engenheiro #" << id << " [" << nome << "] - ";
    if (maquinaAssociada != nullptr) {
        char l = static_cast<char>('a' + maquinaAssociada->getLinha());
        char c = static_cast<char>('a' + maquinaAssociada->getColuna());
        oss << "Atribuido a " << maquinaAssociada->getNomeTipo() << " em " << l << c;
    } else {
        oss << "Livre";
    }
    return oss.str();
}