//
// Created by rodri on 31/10/2026.
//

#include "item.h"
#include <sstream>

Item::Item(const std::string & nome, char caracter, int valor)
    : nome(nome), caracter(caracter), valor(valor) {}

std::string Item::obtemDescricao() const {
    std::ostringstream oss;
    oss << nome << " ('" << caracter << "', " << valor << " creditos)";
    return oss.str();
}

MateriaPrima::MateriaPrima(const std::string & nome, char caracter, int valor,
                           const std::string & nomeRefinado, char caracterRefinado, int valorRefinado)
    : Item(nome, caracter, valor),
      nomeRefinado(nomeRefinado), caracterRefinado(caracterRefinado), valorRefinado(valorRefinado) {}

Item* MateriaPrima::transforma() const {
    return new ProdutoRefinado(nomeRefinado, caracterRefinado, valorRefinado);
}

Item* MateriaPrima::duplica() const {
    return new MateriaPrima(*this);
}

ProdutoRefinado::ProdutoRefinado(const std::string & nome, char caracter, int valor)
    : Item(nome, caracter, valor) {}

Item* ProdutoRefinado::duplica() const {
    return new ProdutoRefinado(*this);
}