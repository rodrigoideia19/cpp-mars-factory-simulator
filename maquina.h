//
// Created by rodri on 31/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_MAQUINA_H
#define TRABALHOPRATICOPOO2627_MAQUINA_H

#include <string>
#include <vector>
#include "item.h"

class Fabrica;

class Maquina {
public:
    Maquina(int lin, int col, char dirSaida, int custo);
    virtual ~Maquina();

    int getLinha() const { return linha; }
    int getColuna() const { return coluna; }
    char getDirecaoSaida() const { return dirSaida; }
    int getCusto() const { return custo; }

    void setDirecaoSaida(char novaDir) { dirSaida = novaDir; }

    virtual char getCaracterRepresentativo() const = 0;
    virtual std::string getNomeTipo() const = 0;
    virtual std::string obtemDescricao() const;
    virtual Maquina* duplica() const = 0;

    virtual bool aceitaItem(const Item* item) const = 0;
    virtual bool recebeItem(Item* item) = 0;
    virtual bool melhora(int & creditos, std::string & msgErro);

    virtual void preparaInstante();
    virtual void tentaEntregar(Fabrica & fabrica);
    virtual void opera(Fabrica & fabrica) = 0;

protected:
    bool jaRecebeuNesteInstante() const { return recebeuNesteInstante; }
    void defineRecebeuNesteInstante(bool valor) { recebeuNesteInstante = valor; }
    int calculaDuracao(int duracaoBase, const Fabrica & fabrica) const;

private:
    int linha;
    int coluna;
    char dirSaida;
    int custo;
    bool recebeuNesteInstante;
};

class Perfuradora : public Maquina {
public:
    Perfuradora(int lin, int col, char dirSaida);
    Perfuradora(const Perfuradora & outro);
    Perfuradora & operator=(const Perfuradora & outro);
    ~Perfuradora() override;

    char getCaracterRepresentativo() const override { return 'P'; }
    std::string getNomeTipo() const override { return "Perfuradora"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item*) const override { return false; }
    bool recebeItem(Item*) override { return false; }
    bool melhora(int & creditos, std::string & msgErro) override;

    void tentaEntregar(Fabrica & fabrica) override;
    void opera(Fabrica & fabrica) override;

private:
    Item* itemPronto;
    int progresso;
    int probPerda;
};

class Transportador : public Maquina {
public:
    Transportador(int lin, int col, char dirSaida);
    Transportador(const Transportador & outro);
    Transportador & operator=(const Transportador & outro);
    ~Transportador() override;

    char getCaracterRepresentativo() const override;
    std::string getNomeTipo() const override { return "Transportador"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;

    void tentaEntregar(Fabrica & fabrica) override;
    void opera(Fabrica & fabrica) override;

private:
    Item* itemAtual;
};

class Refinaria : public Maquina {
public:
    Refinaria(int lin, int col, char dirSaida);
    Refinaria(const Refinaria & outro);
    Refinaria & operator=(const Refinaria & outro);
    ~Refinaria() override;

    char getCaracterRepresentativo() const override { return 'R'; }
    std::string getNomeTipo() const override { return "Refinaria"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;

    void tentaEntregar(Fabrica & fabrica) override;
    void opera(Fabrica & fabrica) override;

private:
    Item* itemEntrada;
    Item* itemPronto;
    int progresso;
};

class Oficina : public Maquina {
public:
    Oficina(int lin, int col, char dirSaida);
    Oficina(const Oficina & outro);
    Oficina & operator=(const Oficina & outro);
    ~Oficina() override;

    char getCaracterRepresentativo() const override { return 'O'; }
    std::string getNomeTipo() const override { return "Oficina"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    bool melhora(int & creditos, std::string & msgErro) override;

    void tentaEntregar(Fabrica & fabrica) override;
    void opera(Fabrica & fabrica) override;

private:
    std::vector<Item*> ingredientes;
    Item* itemPronto;
    bool aProduzir;
    int progresso;
    int melhoriasFeitas;

    int contaIngrediente(const Item & alvo) const;
    void libertaIngredientes();
};

class Silo : public Maquina {
public:
    Silo(int lin, int col, char dirSaida);
    Silo(const Silo & outro);
    Silo & operator=(const Silo & outro);
    ~Silo() override;

    char getCaracterRepresentativo() const override { return 'S'; }
    std::string getNomeTipo() const override { return "Silo"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    bool melhora(int & creditos, std::string & msgErro) override;

    void preparaInstante() override;
    void tentaEntregar(Fabrica & fabrica) override;
    void opera(Fabrica & fabrica) override;

    int getNumItens() const { return numItens; }

private:
    Item** itens;
    int numItens;
    int itensDisponiveis;
    int probPerda;

    void libertaItens();
    Item* retiraMaisAntigo();
};

class Lancador : public Maquina {
public:
    Lancador(int lin, int col, char dirSaida);
    Lancador(const Lancador & outro);
    Lancador & operator=(const Lancador & outro);
    ~Lancador() override;

    char getCaracterRepresentativo() const override { return 'L'; }
    std::string getNomeTipo() const override { return "Lancador"; }
    std::string obtemDescricao() const override;
    Maquina* duplica() const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    bool melhora(int & creditos, std::string & msgErro) override;

    void opera(Fabrica & fabrica) override;

private:
    Item* itemPorLancar;
    int progresso;
    int probPerda;
};

#endif //TRABALHOPRATICOPOO2627_MAQUINA_H