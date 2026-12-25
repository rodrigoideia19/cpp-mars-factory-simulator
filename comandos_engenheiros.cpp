//
// Created by rodri on 20/11/2026.
//

#include "comandos_engenheiros.h"
#include "simulador.h"

std::string ComandoContrata::getSintaxeResumida() const {
    return "contrata <nome> - Contrata um novo engenheiro";
}

std::string ComandoContrata::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: contrata <nome>\n"
        << "Parametros: <nome> nome do engenheiro (uma palavra)\n"
        << "Efeito: Contrata um engenheiro livre com ID unico mediante pagamento inicial.\n"
        << "Falha se: Fabrica inexistente, sintaxe invalida ou creditos insuficientes.\n"
        << "Exemplo: contrata joaquim\n";
    return oss.str();
}

bool ComandoContrata::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string nome;
    if (!(args >> nome) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: contrata <nome>");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->contrataEngenheiro(nome, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoAtribui::getSintaxeResumida() const {
    return "atribui <id> <lc> - Atribui um engenheiro a uma maquina";
}

std::string ComandoAtribui::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: atribui <id> <lc>\n"
        << "Parametros: <id> numero identificador do engenheiro; <lc> posicao da maquina\n"
        << "Efeito: Associa o engenheiro <id> a maquina em <lc>.\n"
        << "Falha se: Fabrica inexistente, ID ou posicao invalidos, ou maquina/engenheiro inexistente.\n"
        << "Exemplo: atribui 2 hr\n";
    return oss.str();
}

bool ComandoAtribui::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string sId, lc;
    if (!(args >> sId >> lc) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: atribui <id> <lc>");
        return false;
    }

    int id = 0;
    if (!extraiInteiroEstrito(sId, id) || id <= 0) {
        sim.mostraMensagem("Erro: O ID do engenheiro deve ser um inteiro positivo.");
        return false;
    }
    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas).");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->atribuiEngenheiro(id, lc, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoDespede::getSintaxeResumida() const {
    return "despede <id> - Despede o engenheiro com o ID indicado";
}

std::string ComandoDespede::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: despede <id>\n"
        << "Parametros: <id> numero identificador do engenheiro\n"
        << "Efeito: Remove o engenheiro da fabrica e cessa o pagamento do seu salario.\n"
        << "Falha se: Fabrica inexistente, ID invalido ou engenheiro nao encontrado.\n"
        << "Exemplo: despede 2\n";
    return oss.str();
}

bool ComandoDespede::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string sId;
    if (!(args >> sId) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: despede <id>");
        return false;
    }

    int id = 0;
    if (!extraiInteiroEstrito(sId, id) || id <= 0) {
        sim.mostraMensagem("Erro: O ID do engenheiro deve ser um inteiro positivo.");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->despedeEngenheiro(id, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}