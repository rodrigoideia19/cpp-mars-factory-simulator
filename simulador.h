//
// Created by rodri on 20/11/2026.
//

#ifndef TRABALHOPRATICOPOO2627_SIMULADOR_H
#define TRABALHOPRATICOPOO2627_SIMULADOR_H

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "Ecra.h"
#include "fabrica.h"
#include "comando.h"

class Simulador {
public:
    Simulador();
    Simulador(const Simulador &) = delete;
    Simulador & operator=(const Simulador &) = delete;
    ~Simulador();

    void corre();
    void processaStream(std::istream & in, bool interativo);

    Fabrica* getFabrica() const { return fabrica; }
    void defineFabrica(Fabrica* nova);

    bool gravaCopia(const std::string & nome);
    bool recuperaCopia(const std::string & nome);

    void mostraEcra();
    void mostraMensagem(const std::string & msg) const;
    void mostraTexto(const std::string & texto) const;
    void termina() { aCorrer = false; }

    const std::vector<Comando*> & getComandos() const { return comandos; }
    Comando* procuraComando(const std::string & nome) const;

private:
    Fabrica* fabrica;
    Ecra ecra;
    std::vector<Comando*> comandos;
    std::map<std::string, Fabrica*> copias;
    bool aCorrer;

    void registaComandos();
};

#endif //TRABALHOPRATICOPOO2627_SIMULADOR_H