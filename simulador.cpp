//
// Created by rodri on 20/11/2026.
//

#include "simulador.h"
#include "comandos_fabrica.h"
#include "comandos_maquinas.h"
#include "comandos_engenheiros.h"
#include "comandos_gerais.h"
#include <sstream>

Simulador::Simulador()
    : fabrica(nullptr), aCorrer(true) {
    registaComandos();
}

Simulador::~Simulador() {
    delete fabrica;
    fabrica = nullptr;

    for (Comando* cmd : comandos) {
        delete cmd;
    }
    comandos.clear();

    for (auto it = copias.begin(); it != copias.end(); ++it) {
        delete it->second;
    }
    copias.clear();
}

void Simulador::registaComandos() {
    comandos.push_back(new ComandoFabrica());
    comandos.push_back(new ComandoCarrega());
    comandos.push_back(new ComandoAvanca());
    comandos.push_back(new ComandoCompra());
    comandos.push_back(new ComandoVende());
    comandos.push_back(new ComandoRoda());
    comandos.push_back(new ComandoMelhora());
    comandos.push_back(new ComandoContrata());
    comandos.push_back(new ComandoAtribui());
    comandos.push_back(new ComandoDespede());
    comandos.push_back(new ComandoEstado());
    comandos.push_back(new ComandoLPosicao());
    comandos.push_back(new ComandoGrava());
    comandos.push_back(new ComandoRecupera());
    comandos.push_back(new ComandoExecuta());
    comandos.push_back(new ComandoAjuda());
    comandos.push_back(new ComandoFim());
}

void Simulador::defineFabrica(Fabrica* nova) {
    delete fabrica;
    fabrica = nova;
}

bool Simulador::gravaCopia(const std::string & nome) {
    if (fabrica == nullptr) {
        return false;
    }
    auto it = copias.find(nome);
    if (it != copias.end()) {
        delete it->second;
        it->second = new Fabrica(*fabrica);
    } else {
        copias.insert({nome, new Fabrica(*fabrica)});
    }
    return true;
}

bool Simulador::recuperaCopia(const std::string & nome) {
    auto it = copias.find(nome);
    if (it == copias.end()) {
        return false;
    }
    defineFabrica(new Fabrica(*(it->second)));
    return true;
}

void Simulador::mostraEcra() {
    if (fabrica != nullptr) {
        fabrica->desenhaNoEcra(ecra);
        ecra.mostra();
    }
}

void Simulador::mostraMensagem(const std::string & msg) const {
    std::cout << msg << "\n";
}

void Simulador::mostraTexto(const std::string & texto) const {
    std::cout << texto;
}

Comando* Simulador::procuraComando(const std::string & nome) const {
    for (Comando* cmd : comandos) {
        if (cmd->getNome() == nome) {
            return cmd;
        }
    }
    return nullptr;
}

void Simulador::corre() {
    std::cout << "Simulador de Fabrica em Marte\n";
    std::cout << "Escreva 'ajuda' para listar todos os comandos disponiveis.\n";
    processaStream(std::cin, true);
}

void Simulador::processaStream(std::istream & in, bool interativo) {
    std::string linha;
    while (aCorrer) {
        if (interativo) {
            std::cout << "\n> ";
        }

        if (!std::getline(in, linha)) {
            break;
        }

        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        std::istringstream iss(linha);
        std::string nomeCmd;
        if (!(iss >> nomeCmd)) {
            continue;
        }

        if (!interativo) {
            std::cout << "\n> " << linha << "\n";
        }

        Comando* cmd = procuraComando(nomeCmd);
        if (cmd == nullptr) {
            std::cout << "Erro: Comando desconhecido '" << nomeCmd
                      << "'. Escreva 'ajuda' para ver a lista de comandos.\n";
        } else {
            cmd->executa(*this, iss);
        }
    }
}