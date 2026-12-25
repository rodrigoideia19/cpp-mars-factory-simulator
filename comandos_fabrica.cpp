//
// Created by rodri on 20/11/2026.
//

#include "comandos_fabrica.h"
#include "simulador.h"

std::string ComandoFabrica::getSintaxeResumida() const {
    return "fabrica <nl> <nc> - Cria a fabrica com dimensoes aleatorias";
}

std::string ComandoFabrica::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: fabrica <nl> <nc>\n"
        << "Parametros: <nl> numero de linhas (1..26); <nc> numero de colunas (1..26)\n"
        << "Efeito: Cria a fabrica com crateras e depositos em posicoes aleatorias.\n"
        << "Falha se: A fabrica ja existir, dimensoes invalidas ou area insuficiente.\n"
        << "Exemplo: fabrica 12 20\n";
    return oss.str();
}

bool ComandoFabrica::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() != nullptr) {
        sim.mostraMensagem("Erro: A fabrica ja foi criada e nao pode ser recriada.");
        return false;
    }

    std::string sNl, sNc;
    if (!(args >> sNl >> sNc) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: fabrica <nl> <nc>");
        return false;
    }

    int nl = 0, nc = 0;
    if (!extraiInteiroEstrito(sNl, nl) || !extraiInteiroEstrito(sNc, nc)) {
        sim.mostraMensagem("Erro: As dimensoes devem ser numeros inteiros.");
        return false;
    }

    Fabrica* nova = new Fabrica(nl, nc);
    if (!nova->isValida()) {
        delete nova;
        sim.mostraMensagem("Erro: Dimensoes invalidas (maximo 26x26 e espaco minimo para depositos e crateras).");
        return false;
    }

    sim.defineFabrica(nova);
    sim.mostraEcra();
    return true;
}

std::string ComandoCarrega::getSintaxeResumida() const {
    return "carrega <nome-do-ficheiro> - Cria a fabrica a partir de um mapa";
}

std::string ComandoCarrega::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: carrega <nome-do-ficheiro>\n"
        << "Parametros: <nome-do-ficheiro> caminho do ficheiro de texto com o mapa\n"
        << "Efeito: Cria a fabrica com base no terreno descrito no ficheiro.\n"
        << "Falha se: A fabrica ja existir, ficheiro inexistente ou formato invalido.\n"
        << "Exemplo: carrega mapa1.txt\n";
    return oss.str();
}

bool ComandoCarrega::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() != nullptr) {
        sim.mostraMensagem("Erro: A fabrica ja foi criada e nao pode ser recriada.");
        return false;
    }

    std::string nomeFicheiro;
    if (!(args >> nomeFicheiro) || temExtra(args)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: carrega <nome-do-ficheiro>");
        return false;
    }

    Fabrica* nova = new Fabrica(nomeFicheiro);
    if (!nova->isValida()) {
        delete nova;
        sim.mostraMensagem("Erro: Nao foi possivel carregar o mapa '" + nomeFicheiro + "'.");
        return false;
    }

    sim.defineFabrica(nova);
    sim.mostraEcra();
    return true;
}

std::string ComandoAvanca::getSintaxeResumida() const {
    return "avanca [n] - Avanca n instantes na simulacao (omissao: 1)";
}

std::string ComandoAvanca::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: avanca [n]\n"
        << "Parametros: [n] numero inteiro positivo de instantes (opcional, por omissao 1)\n"
        << "Efeito: Avanca n instantes um a um, atualizando maquinas e apresentando o ecra.\n"
        << "Falha se: A fabrica nao existir ou n nao for um inteiro positivo.\n"
        << "Exemplo: avanca 5\n";
    return oss.str();
}

bool ComandoAvanca::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    int n = 1;
    std::string sN;
    if (args >> sN) {
        if (!extraiInteiroEstrito(sN, n) || n <= 0) {
            sim.mostraMensagem("Erro: O numero de instantes deve ser um inteiro positivo.");
            return false;
        }
        if (temExtra(args)) {
            sim.mostraMensagem("Erro: Parametros a mais. Use: avanca [n]");
            return false;
        }
    }

    for (int i = 0; i < n; ++i) {
        sim.getFabrica()->avancaInstante();
        sim.mostraEcra();
    }
    return true;
}

std::string ComandoEstado::getSintaxeResumida() const {
    return "estado - Lista o estado geral da fabrica, maquinas e engenheiros";
}

std::string ComandoEstado::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: estado\n"
        << "Parametros: Nenhum\n"
        << "Efeito: Mostra instante, creditos, maquinas, engenheiros e itens enviados.\n"
        << "Falha se: Fabrica inexistente ou parametros a mais.\n"
        << "Exemplo: estado\n";
    return oss.str();
}

bool ComandoEstado::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    if (temExtra(args)) {
        sim.mostraMensagem("Erro: O comando 'estado' nao aceita parametros.");
        return false;
    }

    sim.mostraTexto(sim.getFabrica()->obtemEstado());
    return true;
}

std::string ComandoLPosicao::getSintaxeResumida() const {
    return "lposicao <lc> [n] - Mostra informacao da posicao e raio opcional";
}

std::string ComandoLPosicao::getAjudaDetalhada() const {
    std::ostringstream oss;
    oss << "Sintaxe: lposicao <lc> [n]\n"
        << "Parametros: <lc> posicao central; [n] raio inteiro >= 0 (opcional, por omissao 0)\n"
        << "Efeito: Lista terreno e maquina em <lc> (e vizinhanca no quadrado de raio n).\n"
        << "Falha se: Fabrica inexistente, posicao invalida ou raio negativo/nao inteiro.\n"
        << "Exemplo: lposicao df 2\n";
    return oss.str();
}

bool ComandoLPosicao::executa(Simulador & sim, std::istringstream & args) {
    if (sim.getFabrica() == nullptr) {
        sim.mostraMensagem("Erro: A fabrica ainda nao foi criada.");
        return false;
    }

    std::string lc;
    if (!(args >> lc)) {
        sim.mostraMensagem("Erro: Sintaxe incorreta. Use: lposicao <lc> [n]");
        return false;
    }

    if (!formatoPosicaoValido(lc)) {
        sim.mostraMensagem("Erro: Posicao invalida (use duas letras minusculas).");
        return false;
    }

    int raio = 0;
    std::string sRaio;
    if (args >> sRaio) {
        if (!extraiInteiroEstrito(sRaio, raio) || raio < 0) {
            sim.mostraMensagem("Erro: O raio deve ser um numero inteiro nao negativo.");
            return false;
        }
        if (temExtra(args)) {
            sim.mostraMensagem("Erro: Parametros a mais. Use: lposicao <lc> [n]");
            return false;
        }
    }

    sim.mostraTexto(sim.getFabrica()->obtemInfoPosicao(lc, raio));
    return true;
}