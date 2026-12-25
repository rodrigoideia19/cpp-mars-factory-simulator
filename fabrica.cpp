//
// Created by rodri on 24/10/2026.
//

#include "fabrica.h"

#include <fstream>
#include <sstream>
#include <random>

Fabrica::Fabrica(int nl, int nc)
    : numLinhas(nl), numColunas(nc),
      creditos(Settings::fabrica_creditos_iniciais),
      instanteAtual(0), valida(false) {

    if (numLinhas < 1 || numLinhas > Settings::fabrica_max_linhas ||
        numColunas < 1 || numColunas > Settings::fabrica_max_colunas) {
        return;
    }

    int totalEspeciais = Settings::fabrica_num_crateras +
                         Settings::fabrica_num_depositos_ferro +
                         Settings::fabrica_num_depositos_silicio +
                         Settings::fabrica_num_depositos_gelo;

    if (numLinhas * numColunas < totalEspeciais) {
        return;
    }

    inicializaTerrenoAleatorio();
    resumoUltimoInstante.push_back("Fabrica inicializada");
    valida = true;
}

Fabrica::Fabrica(const std::string & nomeFicheiro)
    : numLinhas(0), numColunas(0),
      creditos(Settings::fabrica_creditos_iniciais),
      instanteAtual(0), valida(false) {

    if (carregaDeFicheiro(nomeFicheiro)) {
        resumoUltimoInstante.push_back("Fabrica carregada");
        valida = true;
    }
}

Fabrica::Fabrica(const Fabrica & outra)
    : numLinhas(0), numColunas(0), creditos(0), instanteAtual(0), valida(false) {
    copiaDe(outra);
}

Fabrica & Fabrica::operator=(const Fabrica & outra) {
    if (this == &outra) {
        return *this;
    }
    libertaRecursos();
    copiaDe(outra);
    return *this;
}

Fabrica::~Fabrica() {
    libertaRecursos();
}

void Fabrica::libertaRecursos() {
    for (Maquina* m : maquinas) {
        delete m;
    }
    maquinas.clear();
    libertaEngenheiros();
}

void Fabrica::libertaEngenheiros() {
    for (Engenheiro* e : engenheiros) {
        delete e;
    }
    engenheiros.clear();
}

void Fabrica::copiaDe(const Fabrica & outra) {
    numLinhas = outra.numLinhas;
    numColunas = outra.numColunas;
    creditos = outra.creditos;
    instanteAtual = outra.instanteAtual;
    valida = outra.valida;
    resumoUltimoInstante = outra.resumoUltimoInstante;
    itensEnviados = outra.itensEnviados;

    for (int l = 0; l < Settings::fabrica_max_linhas; ++l) {
        for (int c = 0; c < Settings::fabrica_max_colunas; ++c) {
            grelha[l][c] = outra.grelha[l][c];
        }
    }

    for (const Maquina* m : outra.maquinas) {
        maquinas.push_back(m->duplica());
    }

    for (const Engenheiro* e : outra.engenheiros) {
        Engenheiro* copia = new Engenheiro(*e);
        copia->desassocia();
        engenheiros.push_back(copia);
    }
}

void Fabrica::verificaAbandonoEngenheiros() {
    if (creditos <= 0 && !engenheiros.empty()) {
        libertaEngenheiros();
        registaEvento("engenheiros abandonaram");
    }
}

Engenheiro* Fabrica::procuraEngenheiro(int id) const {
    for (Engenheiro* e : engenheiros) {
        if (e->getId() == id) {
            return e;
        }
    }
    return nullptr;
}

void Fabrica::colocaTerrenoAleatorio(int quantidade, char tipo) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distLin(0, numLinhas - 1);
    std::uniform_int_distribution<int> distCol(0, numColunas - 1);
    std::uniform_int_distribution<int> distQtd(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);

    int colocados = 0;
    while (colocados < quantidade) {
        int l = distLin(gen);
        int c = distCol(gen);
        if (grelha[l][c].isSolo()) {
            int qtd = (tipo == '#') ? 0 : distQtd(gen);
            grelha[l][c].defineTerreno(tipo, qtd);
            ++colocados;
        }
    }
}

void Fabrica::inicializaTerrenoAleatorio() {
    colocaTerrenoAleatorio(Settings::fabrica_num_crateras, '#');
    colocaTerrenoAleatorio(Settings::fabrica_num_depositos_ferro, '%');
    colocaTerrenoAleatorio(Settings::fabrica_num_depositos_silicio, '$');
    colocaTerrenoAleatorio(Settings::fabrica_num_depositos_gelo, '~');
}

bool Fabrica::carregaDeFicheiro(const std::string & nomeFicheiro) {
    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        return false;
    }

    int nl = 0, nc = 0;
    if (!(ficheiro >> nl >> nc)) {
        return false;
    }

    if (nl < 1 || nl > Settings::fabrica_max_linhas ||
        nc < 1 || nc > Settings::fabrica_max_colunas) {
        return false;
    }

    numLinhas = nl;
    numColunas = nc;

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distQtd(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);

    std::string linha;
    std::getline(ficheiro, linha);

    for (int l = 0; l < numLinhas; ++l) {
        if (!std::getline(ficheiro, linha)) {
            return false;
        }

        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        if (static_cast<int>(linha.length()) != numColunas) {
            return false;
        }

        for (int c = 0; c < numColunas; ++c) {
            char ch = linha[c];
            if (ch == '.') {
                grelha[l][c].defineTerreno(' ', 0);
            } else if (ch == '#') {
                grelha[l][c].defineTerreno('#', 0);
            } else if (ch == '%' || ch == '$' || ch == '~') {
                grelha[l][c].defineTerreno(ch, distQtd(gen));
            } else {
                return false;
            }
        }
    }

    return true;
}

int Fabrica::sorteiaPercentagem() const {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 99);
    return dist(gen);
}

void Fabrica::registaEvento(const std::string & evento) {
    resumoUltimoInstante.push_back(evento);
}

bool Fabrica::ehDeposito(int lin, int col) const {
    if (lin < 0 || lin >= numLinhas || col < 0 || col >= numColunas) {
        return false;
    }
    return grelha[lin][col].isDeposito();
}

bool Fabrica::retiraDoDeposito(int lin, int col, char & tipoDeposito, bool & esgotou) {
    if (!ehDeposito(lin, col)) {
        return false;
    }
    tipoDeposito = grelha[lin][col].getTipoTerreno();
    if (!grelha[lin][col].retiraMateriaPrima(1)) {
        return false;
    }
    esgotou = grelha[lin][col].isSolo();
    return true;
}

void Fabrica::registaEnvioTerra(char caracterItem, int valor) {
    creditos += valor;
    itensEnviados[caracterItem]++;
}

Maquina* Fabrica::obtemMaquinaEm(int lin, int col) const {
    for (Maquina* m : maquinas) {
        if (m->getLinha() == lin && m->getColuna() == col) {
            return m;
        }
    }
    return nullptr;
}

Maquina* Fabrica::obtemMaquinaVizinha(int lin, int col, char dir) const {
    int nLin = lin;
    int nCol = col;

    if (dir == 'c') {
        --nLin;
    } else if (dir == 'b') {
        ++nLin;
    } else if (dir == 'e') {
        --nCol;
    } else if (dir == 'd') {
        ++nCol;
    } else {
        return nullptr;
    }

    if (nLin < 0 || nLin >= numLinhas || nCol < 0 || nCol >= numColunas) {
        return nullptr;
    }

    return obtemMaquinaEm(nLin, nCol);
}

int Fabrica::contaEngenheirosNaMaquina(const Maquina* m) const {
    int total = 0;
    for (const Engenheiro* e : engenheiros) {
        if (e->getMaquinaAssociada() == m) {
            ++total;
        }
    }
    return total;
}

bool Fabrica::compraMaquina(char tipo, const std::string & lc, char dir, std::string & msgErro) {
    int lin = 0, col = 0;
    if (!converteCoordenadas(lc, lin, col)) {
        msgErro = "Posicao invalida: " + lc;
        return false;
    }

    if (grelha[lin][col].isCratera()) {
        msgErro = "Nao e possivel colocar maquinas em cima de uma cratera.";
        return false;
    }

    if (obtemMaquinaEm(lin, col) != nullptr) {
        msgErro = "Ja existe uma maquina na posicao " + lc + ".";
        return false;
    }

    if (dir != 'c' && dir != 'b' && dir != 'e' && dir != 'd') {
        msgErro = "Direcao invalida (use c, b, e ou d).";
        return false;
    }

    Maquina* nova = nullptr;
    if (tipo == 'p') {
        nova = new Perfuradora(lin, col, dir);
    } else if (tipo == 't') {
        nova = new Transportador(lin, col, dir);
    } else if (tipo == 'r') {
        nova = new Refinaria(lin, col, dir);
    } else if (tipo == 'o') {
        nova = new Oficina(lin, col, dir);
    } else if (tipo == 's') {
        nova = new Silo(lin, col, dir);
    } else if (tipo == 'l') {
        nova = new Lancador(lin, col, dir);
    } else {
        msgErro = "Tipo de maquina desconhecido.";
        return false;
    }

    if (creditos < nova->getCusto()) {
        msgErro = "Creditos insuficientes para comprar " + nova->getNomeTipo() +
                  " (custo: " + std::to_string(nova->getCusto()) + ").";
        delete nova;
        return false;
    }

    creditos -= nova->getCusto();
    maquinas.push_back(nova);
    verificaAbandonoEngenheiros();
    return true;
}

bool Fabrica::vendeMaquina(const std::string & lc, std::string & msgErro) {
    int lin = 0, col = 0;
    if (!converteCoordenadas(lc, lin, col)) {
        msgErro = "Posicao invalida: " + lc;
        return false;
    }

    for (auto it = maquinas.begin(); it != maquinas.end(); ++it) {
        if ((*it)->getLinha() == lin && (*it)->getColuna() == col) {
            for (Engenheiro* e : engenheiros) {
                if (e->getMaquinaAssociada() == *it) {
                    e->desassocia();
                }
            }
            int reembolso = ((*it)->getCusto() * Settings::maquina_percentagem_venda) / 100;
            creditos += reembolso;
            delete *it;
            maquinas.erase(it);
            return true;
        }
    }

    msgErro = "Nao existe nenhuma maquina na posicao " + lc + ".";
    return false;
}

bool Fabrica::rodaMaquina(const std::string & lc, char novaDir, std::string & msgErro) {
    int lin = 0, col = 0;
    if (!converteCoordenadas(lc, lin, col)) {
        msgErro = "Posicao invalida: " + lc;
        return false;
    }

    if (novaDir != 'c' && novaDir != 'b' && novaDir != 'e' && novaDir != 'd') {
        msgErro = "Direcao invalida (use c, b, e ou d).";
        return false;
    }

    Maquina* m = obtemMaquinaEm(lin, col);
    if (m == nullptr) {
        msgErro = "Nao existe nenhuma maquina na posicao " + lc + ".";
        return false;
    }

    m->setDirecaoSaida(novaDir);
    return true;
}

bool Fabrica::melhoraMaquina(const std::string & lc, std::string & msgErro) {
    int lin = 0, col = 0;
    if (!converteCoordenadas(lc, lin, col)) {
        msgErro = "Posicao invalida: " + lc;
        return false;
    }

    Maquina* m = obtemMaquinaEm(lin, col);
    if (m == nullptr) {
        msgErro = "Nao existe nenhuma maquina na posicao " + lc + ".";
        return false;
    }

    if (!m->melhora(creditos, msgErro)) {
        return false;
    }

    verificaAbandonoEngenheiros();
    return true;
}

bool Fabrica::contrataEngenheiro(const std::string & nome, std::string & msgErro) {
    if (creditos < Settings::engenheiro_custo_contratacao) {
        msgErro = "Creditos insuficientes para contratar engenheiro (custo: " +
                  std::to_string(Settings::engenheiro_custo_contratacao) + ").";
        return false;
    }

    creditos -= Settings::engenheiro_custo_contratacao;
    engenheiros.push_back(new Engenheiro(nome));
    verificaAbandonoEngenheiros();
    return true;
}

bool Fabrica::atribuiEngenheiro(int id, const std::string & lc, std::string & msgErro) {
    int lin = 0, col = 0;
    if (!converteCoordenadas(lc, lin, col)) {
        msgErro = "Posicao invalida: " + lc;
        return false;
    }

    Engenheiro* e = procuraEngenheiro(id);
    if (e == nullptr) {
        msgErro = "Nao existe nenhum engenheiro com o ID " + std::to_string(id) + ".";
        return false;
    }

    Maquina* m = obtemMaquinaEm(lin, col);
    if (m == nullptr) {
        msgErro = "Nao existe nenhuma maquina na posicao " + lc + ".";
        return false;
    }

    e->atribuiAMaquina(m);
    return true;
}

bool Fabrica::despedeEngenheiro(int id, std::string & msgErro) {
    for (auto it = engenheiros.begin(); it != engenheiros.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            engenheiros.erase(it);
            return true;
        }
    }

    msgErro = "Nao existe nenhum engenheiro com o ID " + std::to_string(id) + ".";
    return false;
}

void Fabrica::avancaInstante() {
    ++instanteAtual;
    resumoUltimoInstante.clear();

    for (Maquina* m : maquinas) {
        m->preparaInstante();
    }

    for (Maquina* m : maquinas) {
        m->tentaEntregar(*this);
    }

    for (Maquina* m : maquinas) {
        m->opera(*this);
    }

    if (!engenheiros.empty()) {
        creditos -= static_cast<int>(engenheiros.size()) * Settings::engenheiro_salario;
        verificaAbandonoEngenheiros();
    }
}

void Fabrica::desenhaNoEcra(Ecra & ecra) const {
    ecra.limpa();

    int colOffset = 3;
    for (int c = 0; c < numColunas; ++c) {
        ecra.escreve(0, colOffset + 1 + c, static_cast<char>('A' + c));
    }

    for (int l = 0; l < numLinhas; ++l) {
        ecra.escreve(1 + 1 + l, 1, static_cast<char>('A' + l));
    }

    int alturaFabrica = numLinhas + 2;
    int larguraFabrica = numColunas + 2;
    ecra.desenhaMoldura(1, colOffset, alturaFabrica, larguraFabrica);

    for (int l = 0; l < numLinhas; ++l) {
        for (int c = 0; c < numColunas; ++c) {
            Maquina* m = obtemMaquinaEm(l, c);
            if (m != nullptr) {
                ecra.escreve(2 + l, colOffset + 1 + c, m->getCaracterRepresentativo());
            } else {
                ecra.escreve(2 + l, colOffset + 1 + c, grelha[l][c].getCaracter());
            }
        }
    }

    int colPainel = colOffset + larguraFabrica + 2;
    int larguraPainel = 34;
    int alturaPainel = (alturaFabrica < 12) ? 12 : alturaFabrica;

    ecra.desenhaMoldura(1, colPainel, alturaPainel, larguraPainel);
    ecra.escreve(2, colPainel + 2, "Instante: " + std::to_string(instanteAtual));
    ecra.escreve(3, colPainel + 2, "Creditos: " + std::to_string(creditos));
    ecra.escreve(4, colPainel + 2, "Maquinas: " + std::to_string(maquinas.size()));
    ecra.escreve(5, colPainel + 2, "Engenheiros: " + std::to_string(engenheiros.size()));
    ecra.escreve(7, colPainel + 2, "No ultimo instante:");

    int linEvento = 8;
    int maxLinEvento = 1 + alturaPainel - 2;
    for (const std::string & ev : resumoUltimoInstante) {
        if (linEvento > maxLinEvento) {
            break;
        }
        ecra.escreve(linEvento, colPainel + 2, ev);
        ++linEvento;
    }
}

bool Fabrica::converteCoordenadas(const std::string & lc, int & lin, int & col) const {
    if (lc.length() != 2) {
        return false;
    }
    if (lc[0] < 'a' || lc[0] > 'z' || lc[1] < 'a' || lc[1] > 'z') {
        return false;
    }
    lin = lc[0] - 'a';
    col = lc[1] - 'a';
    return (lin >= 0 && lin < numLinhas && col >= 0 && col < numColunas);
}

std::string Fabrica::obtemInfoPosicao(const std::string & lc, int raio) const {
    int centroLin = 0, centroCol = 0;
    if (!converteCoordenadas(lc, centroLin, centroCol)) {
        return "Posicao invalida: " + lc + "\n";
    }

    if (raio < 0) {
        raio = 0;
    }

    std::ostringstream oss;
    int linMin = (centroLin - raio < 0) ? 0 : centroLin - raio;
    int linMax = (centroLin + raio >= numLinhas) ? numLinhas - 1 : centroLin + raio;
    int colMin = (centroCol - raio < 0) ? 0 : centroCol - raio;
    int colMax = (centroCol + raio >= numColunas) ? numColunas - 1 : centroCol + raio;

    for (int l = linMin; l <= linMax; ++l) {
        for (int c = colMin; c <= colMax; ++c) {
            char letraLin = static_cast<char>('a' + l);
            char letraCol = static_cast<char>('a' + c);
            oss << "[" << letraLin << letraCol << "] "
                << grelha[l][c].obtemDescricao();
            Maquina* m = obtemMaquinaEm(l, c);
            if (m != nullptr) {
                oss << " | " << m->obtemDescricao()
                    << " | Engenheiros: " << contaEngenheirosNaMaquina(m);
            }
            oss << "\n";
        }
    }

    return oss.str();
}

std::string Fabrica::obtemEstado() const {
    std::ostringstream oss;
    oss << "=== ESTADO DA FABRICA ===\n";
    oss << "Instante atual: " << instanteAtual << "\n";
    oss << "Creditos: " << creditos << "\n";
    oss << "Maquinas (" << maquinas.size() << "):\n";
    if (maquinas.empty()) {
        oss << "  (nenhuma)\n";
    } else {
        for (const Maquina* m : maquinas) {
            oss << "  - " << m->obtemDescricao()
                << " | Engenheiros: " << contaEngenheirosNaMaquina(m) << "\n";
        }
    }
    oss << "Engenheiros (" << engenheiros.size() << "):\n";
    if (engenheiros.empty()) {
        oss << "  (nenhum)\n";
    } else {
        for (const Engenheiro* e : engenheiros) {
            oss << "  - " << e->obtemDescricao() << "\n";
        }
    }
    oss << "Itens enviados para a Terra:\n";
    if (itensEnviados.empty()) {
        oss << "  (nenhum)\n";
    } else {
        for (const auto & par : itensEnviados) {
            oss << "  - " << par.first << ": " << par.second << "\n";
        }
    }
    return oss.str();
}