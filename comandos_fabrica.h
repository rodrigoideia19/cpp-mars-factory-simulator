//
// Created by rodri on 20/11/2026.
//

#ifndef TRABALHOPRATICOPOO2627_COMANDOS_FABRICA_H
#define TRABALHOPRATICOPOO2627_COMANDOS_FABRICA_H

#include "comando.h"

class ComandoFabrica : public Comando {
public:
    std::string getNome() const override { return "fabrica"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoCarrega : public Comando {
public:
    std::string getNome() const override { return "carrega"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoAvanca : public Comando {
public:
    std::string getNome() const override { return "avanca"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoEstado : public Comando {
public:
    std::string getNome() const override { return "estado"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoLPosicao : public Comando {
public:
    std::string getNome() const override { return "lposicao"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

#endif //TRABALHOPRATICOPOO2627_COMANDOS_FABRICA_H