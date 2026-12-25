//
// Created by rodri on 20/11/2026.
//

#ifndef TRABALHOPRATICOPOO2627_COMANDOS_GERAIS_H
#define TRABALHOPRATICOPOO2627_COMANDOS_GERAIS_H

#include "comando.h"

class ComandoGrava : public Comando {
public:
    std::string getNome() const override { return "grava"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoRecupera : public Comando {
public:
    std::string getNome() const override { return "recupera"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoExecuta : public Comando {
public:
    std::string getNome() const override { return "executa"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoAjuda : public Comando {
public:
    std::string getNome() const override { return "ajuda"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoFim : public Comando {
public:
    std::string getNome() const override { return "fim"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

#endif //TRABALHOPRATICOPOO2627_COMANDOS_GERAIS_H