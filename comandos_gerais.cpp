//
// Created by rodri on 20/11/2026.
//

#include "comandos_gerais.h"
#include "simulador.h"
#include <fstream>

std::string ComandoGrava::getSintaxeResumida() const {
    return "grava <nome> - Guarda em memoria uma copia da fabrica";
}

std::string ComandoGrava::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: grava <nome>\n"
        << "Parametros: <nome> identificador da copia em memoria\n"
        << "Efeito: Salvaguarda o estado atual da fabrica associado ao nome indicado.\n"
        << "Falha se: Fabrica inexistente ou sintaxe incorreta.\n"
        << "Exemplo: grava antes\n";
    return oss.str();
}

bool ComandoGrava::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string nome;
    if (!(args >> nome) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: grava <nome>");
        return false;
    }

    sim.gravaCopia(nome);
    sim.mostraMensagem("Copia '" + nome + "' gravada com sucesso.");
    return true;
}

std::string ComandoRecupera::getSintaxeResumida() const {
    return "recupera <nome> - Recupera uma copia gravada da fabrica";
}

std::string ComandoRecupera::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: recupera <nome>\n"
        << "Parametros: <nome> identificador da copia guardada\n"
        << "Efeito: Restaura a fabrica para o estado guardado sob <nome>.\n"
        << "Falha se: Fabrica inexistente, sintaxe incorreta ou copia inexistente.\n"
        << "Exemplo: recupera antes\n";
    return oss.str();
}

bool ComandoRecupera::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string nome;
    if (!(args >> nome) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: recupera <nome>");
        return false;
    }

    if (!sim.recuperaCopia(nome)) {
        sim.mostraMensagem("Erro: Nao existe nenhuma copia gravada com o nome '" + nome + "'.");
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoExecuta::getSintaxeResumida() const {
    return "executa <nome-do-ficheiro> - Executa comandos a partir de um ficheiro";
}

std::string ComandoExecuta::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: executa <nome-do-ficheiro>\n"
        << "Parametros: <nome-do-ficheiro> ficheiro de texto com um comando por linha\n"
        << "Efeito: Le e executa os comandos do ficheiro usando o mesmo motor do teclado.\n"
        << "Falha se: Sintaxe incorreta ou ficheiro inexistente.\n"
        << "Exemplo: executa teste1.txt\n";
    return oss.str();
}

bool ComandoExecuta::executa(Simulador & sim, std::istringstream & args) {
    std::string nomeFicheiro;
    if (!(args >> nomeFicheiro) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: executa <nome-do-ficheiro>");
        return false;
    }

    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        sim.mostraMensagem("Erro: Nao foi possivel abrir o ficheiro '" + nomeFicheiro + "'.");
        return false;
    }

    sim.processaStream(ficheiro, false);
    return true;
}

std::string ComandoAjuda::getSintaxeResumida() const {
    return "ajuda [comando] - Lista comandos ou mostra ajuda detalhada";
}

std::string ComandoAjuda::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: ajuda [comando]\n"
        << "Parametros: [comando] nome de um comando especifico (opcional)\n"
        << "Efeito: Sem parametro lista todos os comandos; com parametro mostra detalhes desse comando.\n"
        << "Falha se: O comando indicado nao existir ou houver parametros a mais.\n"
        << "Exemplo: ajuda compra\n";
    return oss.str();
}

bool ComandoAjuda::executa(Simulador & sim, std::istringstream & args) {
    std::string nomeCmd;
    if (!(args >> nomeCmd)) {
        std::ostringstream oss;
        oss << "=== LISTA DE COMANDOS ===\n";
        for (const Comando* cmd : sim.getComandos()) {
            oss << "  " << cmd->getSintaxeResumida() << "\n";
        }
        sim.mostraTexto(oss.str());
        return true;
    }

    if (temExtra(args)) {
        sim.mostraMensagem("Erro: Parametros a mais. Use: ajuda [comando]");
        return false;
    }

    Comando* cmd = sim.procuraComando(nomeCmd);
    if (cmd == nullptr) {
        sim.mostraMensagem("Erro: Comando desconhecido '" + nomeCmd + "'.");
        return false;
    }

    sim.mostraTexto(cmd->getAjudaDetalhada());
    return true;
}

std::string ComandoFim::getSintaxeResumida() const {
    return "fim - Encerra o simulador libertando todos os recursos";
}

std::string ComandoFim::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: fim\n"
        << "Parametros: Nenhum\n"
        << "Efeito: Encerra o programa de forma limpa, libertando toda a memoria alocada.\n"
        << "Falha se: Forem indicados parametros adicionais.\n"
        << "Exemplo: fim\n";
    return oss.str();
}

bool ComandoFim::executa(Simulador & sim, std::istringstream & args) {
    if (temExtra(args)) {
        sim.mostraMensagem("Erro: O comando 'fim' nao aceita parametros.");
        return false;
    }

    sim.mostraMensagem("Programa terminado com sucesso.");
    sim.termina();
    return true;
}