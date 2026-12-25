//
// Created by rodri on 20/11/2026.
//

#ifndef TRABALHOPRATICOPOO2627_COMANDOS_MAQUINAS_H
#define TRABALHOPRATICOPOO2627_COMANDOS_MAQUINAS_H

#include "comando.h"

class ComandoCompra : public Comando {
public:
    std::string getNome() const override { return "compra"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoVende : public Comando {
public:
    std::string getNome() const override { return "vende"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoRoda : public Comando {
public:
    std::string getNome() const override { return "roda"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

class ComandoMelhora : public Comando {
public:
    std::string getNome() const override { return "melhora"; }
    std::string getSintaxeResumida() const override;
    std::string getAjudaDetalhada() const override;
    bool executa(Simulador & sim, std::istringstream & args) override;
};

#endif //TRABALHOPRATICOPOO2627_COMANDOS_MAQUINAS_H