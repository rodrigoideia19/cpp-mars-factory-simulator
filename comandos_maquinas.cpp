//
// Created by rodri on 20/11/2026.
//

#include "comandos_maquinas.h"
#include "simulador.h"

std::string ComandoCompra::getSintaxeResumida() const {
    return "compra <tipo> <lc> <dir> - Compra e coloca uma maquina";
}

std::string ComandoCompra::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: compra <tipo> <lc> <dir>\n"
        << "Parametros: <tipo> p|t|r|o|s|l; <lc> posicao (duas letras); <dir> c|b|e|d\n"
        << "Efeito: Compra a maquina indicada e coloca-a em <lc> orientada para <dir>.\n"
        << "Falha se: Fabrica inexistente, posicao ocupada/cratera/invalida ou creditos insuficientes.\n"
        << "Exemplo: compra s ce d\n";
    return oss.str();
}

bool ComandoCompra::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string sTipo, lc, sDir;
    if (!(args >> sTipo >> lc >> sDir) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: compra <tipo> <lc> <dir>");
        return false;
    }

    char tipo = ' ';
    char dir = ' ';
    if (!tipoMaquinaValido(sTipo, tipo)) {
        sim.mostraMensagem("Erro: Tipo de maquina invalido (use p, t, r, o, s ou l).");
        return false;
    }
    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas, ex: ce).");
        return false;
    }
    if (!direcaoValida(sDir, dir)) {
        sim.mostraMensagem("Erro: Direcao invalida (use c, b, e ou d).");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->compraMaquina(tipo, lc, dir, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoVende::getSintaxeResumida() const {
    return "vende <lc> - Vende a maquina na posicao indicada";
}

std::string ComandoVende::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: vende <lc>\n"
        << "Parametros: <lc> posicao da maquina (duas letras)\n"
        << "Efeito: Remove a maquina em <lc>, devolve 50% do custo e perde os seus itens.\n"
        << "Falha se: Fabrica inexistente, posicao invalida ou sem maquina nessa posicao.\n"
        << "Exemplo: vende ce\n";
    return oss.str();
}

bool ComandoVende::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string lc;
    if (!(args >> lc) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: vende <lc>");
        return false;
    }

    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas).");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->vendeMaquina(lc, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoRoda::getSintaxeResumida() const {
    return "roda <lc> <dir> - Altera a direcao de saida de uma maquina";
}

std::string ComandoRoda::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: roda <lc> <dir>\n"
        << "Parametros: <lc> posicao da maquina; <dir> nova direcao (c, b, e ou d)\n"
        << "Efeito: Altera a direcao de saida da maquina colocada em <lc>.\n"
        << "Falha se: Fabrica inexistente, posicao/direcao invalida ou sem maquina em <lc>.\n"
        << "Exemplo: roda ce b\n";
    return oss.str();
}

bool ComandoRoda::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string lc, sDir;
    if (!(args >> lc >> sDir) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: roda <lc> <dir>");
        return false;
    }

    char dir = ' ';
    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas).");
        return false;
    }
    if (!direcaoValida(sDir, dir)) {
        sim.mostraMensagem("Erro: Direcao invalida (use c, b, e ou d).");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->rodaMaquina(lc, dir, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}

std::string ComandoMelhora::getSintaxeResumida() const {
    return "melhora <lc> - Melhora a maquina na posicao indicada";
}

std::string ComandoMelhora::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: melhora <lc>\n"
        << "Parametros: <lc> posicao da maquina a melhorar (duas letras)\n"
        << "Efeito: Aplica melhoria a maquina em <lc> mediante pagamento do custo respetivo.\n"
        << "Falha se: Fabrica inexistente, posicao invalida, sem maquina ou sem creditos.\n"
        << "Exemplo: melhora hi\n";
    return oss.str();
}

bool ComandoMelhora::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string lc;
    if (!(args >> lc) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: melhora <lc>");
        return false;
    }

    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas).");
        return false;
    }

    std::string msgErro;
    if (!sim.getFabrica()->melhoraMaquina(lc, msgErro)) {
        sim.mostraMensagem("Erro: " + msgErro);
        return false;
    }

    sim.mostraEcra();
    return true;
}