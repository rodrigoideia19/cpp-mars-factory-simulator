//
// Created by rodri on 31/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_ITEM_H
#define TRABALHOPRATICOPOO2627_ITEM_H

#include <string>

class Item {
public:
    Item(const std::string & nome, char caracter, int valor);
    virtual ~Item() = default;

    std::string getNome() const { return nome; }
    char getCaracter() const { return caracter; }
    int getValor() const { return valor; }

    bool operator==(const Item & outro) const { return caracter == outro.caracter; }

    virtual bool isMateriaPrima() const { return false; }
    virtual Item* transforma() const { return nullptr; }
    virtual std::string obtemDescricao() const;
    virtual Item* duplica() const = 0;

private:
    std::string nome;
    char caracter;
    int valor;
};

class MateriaPrima : public Item {
public:
    MateriaPrima(const std::string & nome, char caracter, int valor,
                 const std::string & nomeRefinado, char caracterRefinado, int valorRefinado);

    bool isMateriaPrima() const override { return true; }
    Item* transforma() const override;
    Item* duplica() const override;

private:
    std::string nomeRefinado;
    char caracterRefinado;
    int valorRefinado;
};

class ProdutoRefinado : public Item {
public:
    ProdutoRefinado(const std::string & nome, char caracter, int valor);
    Item* duplica() const override;
};

#endif //TRABALHOPRATICOPOO2627_ITEM_H