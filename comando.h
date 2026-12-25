//
// Created by rodri on 31/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_COMANDO_H
#define TRABALHOPRATICOPOO2627_COMANDO_H

#include <sstream>
#include <string>

class Simulador;

class Comando {
public:
    virtual ~Comando() = default;

    virtual std::string getNome() const = 0;
    virtual std::string getSintaxeResumida() const = 0;
    virtual std::string getAjudaDetalhada() const = 0;
    virtual bool executa(Simulador & sim, std::istringstream & args) = 0;

protected:
    bool temExtra(std::istringstream & args) const;
    bool extraiInteiroEstrito(const std::string & texto, int & valor) const;
    bool formatoPosicaoValido(const std::string & lc) const;
    bool direcaoValida(const std::string & texto, char & dir) const;
    bool tipoMaquinaValido(const std::string & texto, char & tipo) const;
};

#endif //TRABALHOPRATICOPOO2627_COMANDO_H