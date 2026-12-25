//
// Created by rodri on 31/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_ENGENHEIRO_H
#define TRABALHOPRATICOPOO2627_ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
public:
    Engenheiro(const std::string & nome);

    int getId() const { return id; }
    std::string getNome() const { return nome; }
    bool isLivre() const { return maquinaAssociada == nullptr; }
    Maquina* getMaquinaAssociada() const { return maquinaAssociada; }

    void atribuiAMaquina(Maquina* m);
    void desassocia();

    std::string obtemDescricao() const;

private:
    static int proximoId;
    int id;
    std::string nome;
    Maquina* maquinaAssociada;
};

#endif //TRABALHOPRATICOPOO2627_ENGENHEIRO_H