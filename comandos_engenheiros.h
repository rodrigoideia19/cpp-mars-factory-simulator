//
// Created by rodri on 20/11/2026.
//

#ifndef TRABALHOPRATICOPOO2627_COMANDOS_ENGENHEIROS_H
#define TRABALHOPRATICOPOO2627_COMANDOS_ENGENHEIROS_H

#include "comando.h"

class ComandoContrata : public Comando {
public:
    std::string getNome() const override { return "contrata"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoAtribui : public Comando {
public:
    std::string getNome() const override { return "atribui"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoDespede : public Comando {
public:
    std::string getNome() const override { return "despede"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

#endif //TRABALHOPRATICOPOO2627_COMANDOS_ENGENHEIROS_H