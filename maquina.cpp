//
// Created by rodri on 31/10/2026.
//

#include "maquina.h"
#include "fabrica.h"
#include "Settings.h"
#include <sstream>

Maquina::Maquina(int lin, int col, char dirSaida, int custo)
    : linha(lin), coluna(col), dirSaida(dirSaida), custo(custo), recebeuNesteInstante(false) {}

Maquina::~Maquina() = default;

std::string Maquina::obtemDescricao() const {
    std::ostringstream oss;
    char l = static_cast<char>('a' + linha);
    char c = static_cast<char>('a' + coluna);
    oss << getNomeTipo() << " em " << l << c << " (dir: " << dirSaida << ")";
    return oss.str();
}

bool Maquina::melhora(int &, std::string & msgErro) {
    msgErro = getNomeTipo() + " nao e melhoravel.";
    return false;
}

void Maquina::preparaInstante() {
    recebeuNesteInstante = false;
}

void Maquina::tentaEntregar(Fabrica &) {}

int Maquina::calculaDuracao(int duracaoBase, const Fabrica & fabrica) const {
    int numEng = fabrica.contaEngenheirosNaMaquina(this);
    int duracao = duracaoBase - numEng * Settings::engenheiro_reducao_duracao;
    if (duracao < Settings::maquina_duracao_minima) {
        duracao = Settings::maquina_duracao_minima;
    }
    return duracao;
}

Perfuradora::Perfuradora(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::perfuradora_custo),
      itemPronto(nullptr), progresso(0), probPerda(Settings::perfuradora_prob_perda) {}

Perfuradora::Perfuradora(const Perfuradora & outro)
    : Maquina(outro), itemPronto(nullptr), progresso(outro.progresso), probPerda(outro.probPerda) {
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
}

Perfuradora & Perfuradora::operator=(const Perfuradora & outro) {
    if (this == &outro) {
        return *this;
    }
    delete itemPronto;
    itemPronto = nullptr;
    Maquina::operator=(outro);
    progresso = outro.progresso;
    probPerda = outro.probPerda;
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
    return *this;
}

Perfuradora::~Perfuradora() {
    delete itemPronto;
}

Maquina* Perfuradora::duplica() const {
    return new Perfuradora(*this);
}

bool Perfuradora::melhora(int & creditos, std::string & msgErro) {
    if (probPerda <= 0) {
        msgErro = "A perfuradora ja atingiu 0% de probabilidade de perda.";
        return false;
    }
    if (creditos < Settings::perfuradora_melhoria_custo) {
        msgErro = "Creditos insuficientes para melhorar a perfuradora (custo: " +
                  std::to_string(Settings::perfuradora_melhoria_custo) + ").";
        return false;
    }
    creditos -= Settings::perfuradora_melhoria_custo;
    probPerda -= Settings::perfuradora_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

void Perfuradora::tentaEntregar(Fabrica & fabrica) {
    if (itemPronto == nullptr) {
        return;
    }
    Maquina* vizinha = fabrica.obtemMaquinaVizinha(getLinha(), getColuna(), getDirecaoSaida());
    if (vizinha != nullptr && vizinha->aceitaItem(itemPronto)) {
        vizinha->recebeItem(itemPronto);
        itemPronto = nullptr;
    }
}

void Perfuradora::opera(Fabrica & fabrica) {
    if (itemPronto != nullptr) {
        return;
    }
    if (!fabrica.ehDeposito(getLinha(), getColuna())) {
        progresso = 0;
        return;
    }

    ++progresso;
    int duracao = calculaDuracao(Settings::perfuradora_periodo, fabrica);
    if (progresso < duracao) {
        return;
    }

    progresso = 0;
    char tipoDep = ' ';
    bool esgotou = false;
    if (!fabrica.retiraDoDeposito(getLinha(), getColuna(), tipoDep, esgotou)) {
        return;
    }

    char l = static_cast<char>('a' + getLinha());
    char c = static_cast<char>('a' + getColuna());
    if (esgotou) {
        std::ostringstream oss;
        oss << "deposito esgotado em " << l << c;
        fabrica.registaEvento(oss.str());
    }

    if (probPerda > 0 && fabrica.sorteiaPercentagem() < probPerda) {
        std::ostringstream oss;
        oss << "perfuradora perdeu item em " << l << c;
        fabrica.registaEvento(oss.str());
        return;
    }

    if (tipoDep == '%') {
        itemPronto = new MateriaPrima("Minerio de ferro", 'f', Settings::valor_minerio_ferro,
                                      "Placa de ferro", 'p', Settings::valor_placa_ferro);
    } else if (tipoDep == '$') {
        itemPronto = new MateriaPrima("Silicio bruto", 's', Settings::valor_silicio_bruto,
                                      "Silicio puro", 'i', Settings::valor_silicio_puro);
    } else if (tipoDep == '~') {
        itemPronto = new MateriaPrima("Gelo", 'g', Settings::valor_gelo,
                                      "Agua", 'a', Settings::valor_agua);
    }
}

std::string Perfuradora::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao()
        << " | Perda: " << probPerda << "% | Progresso: " << progresso
        << " | Item: " << (itemPronto != nullptr ? std::string(1, itemPronto->getCaracter()) : "nenhum");
    return oss.str();
}

Transportador::Transportador(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::transportador_custo), itemAtual(nullptr) {}

Transportador::Transportador(const Transportador & outro)
    : Maquina(outro), itemAtual(nullptr) {
    if (outro.itemAtual != nullptr) {
        itemAtual = outro.itemAtual->duplica();
    }
}

Transportador & Transportador::operator=(const Transportador & outro) {
    if (this == &outro) {
        return *this;
    }
    delete itemAtual;
    itemAtual = nullptr;
    Maquina::operator=(outro);
    if (outro.itemAtual != nullptr) {
        itemAtual = outro.itemAtual->duplica();
    }
    return *this;
}

Transportador::~Transportador() {
    delete itemAtual;
}

Maquina* Transportador::duplica() const {
    return new Transportador(*this);
}

char Transportador::getCaracterRepresentativo() const {
    if (itemAtual != nullptr) {
        return itemAtual->getCaracter();
    }
    if (getDirecaoSaida() == 'c') return '^';
    if (getDirecaoSaida() == 'b') return 'v';
    if (getDirecaoSaida() == 'e') return '<';
    return '>';
}

bool Transportador::aceitaItem(const Item* item) const {
    return item != nullptr && itemAtual == nullptr;
}

bool Transportador::recebeItem(Item* item) {
    if (!aceitaItem(item)) {
        return false;
    }
    itemAtual = item;
    defineRecebeuNesteInstante(true);
    return true;
}

void Transportador::tentaEntregar(Fabrica & fabrica) {
    if (itemAtual == nullptr || jaRecebeuNesteInstante()) {
        return;
    }
    Maquina* vizinha = fabrica.obtemMaquinaVizinha(getLinha(), getColuna(), getDirecaoSaida());
    if (vizinha != nullptr && vizinha->aceitaItem(itemAtual)) {
        vizinha->recebeItem(itemAtual);
        itemAtual = nullptr;
    }
}

void Transportador::opera(Fabrica &) {}

std::string Transportador::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao()
        << " | Item: " << (itemAtual != nullptr ? itemAtual->obtemDescricao() : "vazio");
    return oss.str();
}

Refinaria::Refinaria(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::refinaria_custo),
      itemEntrada(nullptr), itemPronto(nullptr), progresso(0) {}

Refinaria::Refinaria(const Refinaria & outro)
    : Maquina(outro), itemEntrada(nullptr), itemPronto(nullptr), progresso(outro.progresso) {
    if (outro.itemEntrada != nullptr) {
        itemEntrada = outro.itemEntrada->duplica();
    }
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
}

Refinaria & Refinaria::operator=(const Refinaria & outro) {
    if (this == &outro) {
        return *this;
    }
    delete itemEntrada;
    delete itemPronto;
    itemEntrada = nullptr;
    itemPronto = nullptr;
    Maquina::operator=(outro);
    progresso = outro.progresso;
    if (outro.itemEntrada != nullptr) {
        itemEntrada = outro.itemEntrada->duplica();
    }
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
    return *this;
}

Refinaria::~Refinaria() {
    delete itemEntrada;
    delete itemPronto;
}

Maquina* Refinaria::duplica() const {
    return new Refinaria(*this);
}

bool Refinaria::aceitaItem(const Item* item) const {
    return item != nullptr && item->isMateriaPrima() && itemEntrada == nullptr && itemPronto == nullptr;
}

bool Refinaria::recebeItem(Item* item) {
    if (!aceitaItem(item)) {
        return false;
    }
    itemEntrada = item;
    progresso = 0;
    defineRecebeuNesteInstante(true);
    return true;
}

void Refinaria::tentaEntregar(Fabrica & fabrica) {
    if (itemPronto == nullptr) {
        return;
    }
    Maquina* vizinha = fabrica.obtemMaquinaVizinha(getLinha(), getColuna(), getDirecaoSaida());
    if (vizinha != nullptr && vizinha->aceitaItem(itemPronto)) {
        vizinha->recebeItem(itemPronto);
        itemPronto = nullptr;
    }
}

void Refinaria::opera(Fabrica & fabrica) {
    if (itemEntrada == nullptr) {
        return;
    }
    ++progresso;
    int duracao = calculaDuracao(Settings::refinaria_duracao, fabrica);
    if (progresso >= duracao) {
        itemPronto = itemEntrada->transforma();
        delete itemEntrada;
        itemEntrada = nullptr;
        progresso = 0;
    }
}

std::string Refinaria::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao() << " | ";
    if (itemPronto != nullptr) {
        oss << "Pronto: " << itemPronto->getCaracter();
    } else if (itemEntrada != nullptr) {
        oss << "A refinar: " << itemEntrada->getCaracter() << " (progresso: " << progresso << ")";
    } else {
        oss << "Vazia";
    }
    return oss.str();
}

Oficina::Oficina(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::oficina_custo),
      itemPronto(nullptr), aProduzir(false), progresso(0), melhoriasFeitas(0) {}

Oficina::Oficina(const Oficina & outro)
    : Maquina(outro), itemPronto(nullptr), aProduzir(outro.aProduzir),
      progresso(outro.progresso), melhoriasFeitas(outro.melhoriasFeitas) {
    for (const Item* ing : outro.ingredientes) {
        ingredientes.push_back(ing->duplica());
    }
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
}

Oficina & Oficina::operator=(const Oficina & outro) {
    if (this == &outro) {
        return *this;
    }
    libertaIngredientes();
    delete itemPronto;
    itemPronto = nullptr;
    Maquina::operator=(outro);
    aProduzir = outro.aProduzir;
    progresso = outro.progresso;
    melhoriasFeitas = outro.melhoriasFeitas;
    for (const Item* ing : outro.ingredientes) {
        ingredientes.push_back(ing->duplica());
    }
    if (outro.itemPronto != nullptr) {
        itemPronto = outro.itemPronto->duplica();
    }
    return *this;
}

Oficina::~Oficina() {
    libertaIngredientes();
    delete itemPronto;
}

void Oficina::libertaIngredientes() {
    for (Item* ing : ingredientes) {
        delete ing;
    }
    ingredientes.clear();
}

int Oficina::contaIngrediente(const Item & alvo) const {
    int total = 0;
    for (const Item* ing : ingredientes) {
        if (*ing == alvo) {
            ++total;
        }
    }
    return total;
}

Maquina* Oficina::duplica() const {
    return new Oficina(*this);
}

bool Oficina::aceitaItem(const Item* item) const {
    if (item == nullptr || itemPronto != nullptr || aProduzir) {
        return false;
    }

    ProdutoRefinado placa("Placa de ferro", 'p', Settings::valor_placa_ferro);
    ProdutoRefinado silicio("Silicio puro", 'i', Settings::valor_silicio_puro);
    ProdutoRefinado agua("Agua", 'a', Settings::valor_agua);

    if (*item == placa) {
        return contaIngrediente(placa) < Settings::oficina_receita_placas_ferro;
    }
    if (*item == silicio) {
        return contaIngrediente(silicio) < Settings::oficina_receita_silicio_puro;
    }
    if (*item == agua) {
        return contaIngrediente(agua) < Settings::oficina_receita_agua;
    }
    return false;
}

bool Oficina::recebeItem(Item* item) {
    if (!aceitaItem(item)) {
        return false;
    }
    ingredientes.push_back(item);
    defineRecebeuNesteInstante(true);

    ProdutoRefinado placa("Placa de ferro", 'p', Settings::valor_placa_ferro);
    ProdutoRefinado silicio("Silicio puro", 'i', Settings::valor_silicio_puro);
    ProdutoRefinado agua("Agua", 'a', Settings::valor_agua);

    if (contaIngrediente(placa) >= Settings::oficina_receita_placas_ferro &&
        contaIngrediente(silicio) >= Settings::oficina_receita_silicio_puro &&
        contaIngrediente(agua) >= Settings::oficina_receita_agua) {
        libertaIngredientes();
        aProduzir = true;
        progresso = 0;
    }
    return true;
}

bool Oficina::melhora(int & creditos, std::string & msgErro) {
    if (melhoriasFeitas >= Settings::oficina_melhoria_max) {
        msgErro = "A oficina ja atingiu o numero maximo de melhorias.";
        return false;
    }
    if (creditos < Settings::oficina_melhoria_custo) {
        msgErro = "Creditos insuficientes para melhorar a oficina (custo: " +
                  std::to_string(Settings::oficina_melhoria_custo) + ").";
        return false;
    }
    creditos -= Settings::oficina_melhoria_custo;
    ++melhoriasFeitas;
    return true;
}

void Oficina::tentaEntregar(Fabrica & fabrica) {
    if (itemPronto == nullptr) {
        return;
    }
    Maquina* vizinha = fabrica.obtemMaquinaVizinha(getLinha(), getColuna(), getDirecaoSaida());
    if (vizinha != nullptr && vizinha->aceitaItem(itemPronto)) {
        vizinha->recebeItem(itemPronto);
        itemPronto = nullptr;
    }
}

void Oficina::opera(Fabrica & fabrica) {
    if (!aProduzir) {
        return;
    }
    ++progresso;
    int durBase = Settings::oficina_duracao - melhoriasFeitas * Settings::oficina_melhoria_reducao_duracao;
    int duracao = calculaDuracao(durBase, fabrica);
    if (progresso >= duracao) {
        itemPronto = new ProdutoRefinado("Kit de habitat", 'k', Settings::valor_kit_habitat);
        aProduzir = false;
        progresso = 0;
    }
}

std::string Oficina::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao() << " | Melhorias: " << melhoriasFeitas << " | ";
    if (itemPronto != nullptr) {
        oss << "Pronto: " << itemPronto->getCaracter();
    } else if (aProduzir) {
        oss << "A produzir kit (progresso: " << progresso << ")";
    } else {
        oss << "Ingredientes (" << ingredientes.size() << "): ";
        if (ingredientes.empty()) {
            oss << "nenhum";
        } else {
            for (size_t i = 0; i < ingredientes.size(); ++i) {
                oss << ingredientes[i]->getCaracter();
                if (i + 1 < ingredientes.size()) {
                    oss << ", ";
                }
            }
        }
    }
    return oss.str();
}

Silo::Silo(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::silo_custo),
      itens(nullptr), numItens(0), itensDisponiveis(0), probPerda(Settings::silo_prob_perda) {}

Silo::Silo(const Silo & outro)
    : Maquina(outro), itens(nullptr), numItens(outro.numItens),
      itensDisponiveis(outro.itensDisponiveis), probPerda(outro.probPerda) {
    if (numItens > 0) {
        itens = new Item*[numItens];
        for (int i = 0; i < numItens; ++i) {
            itens[i] = outro.itens[i]->duplica();
        }
    }
}

Silo & Silo::operator=(const Silo & outro) {
    if (this == &outro) {
        return *this;
    }

    libertaItens();
    Maquina::operator=(outro);

    numItens = outro.numItens;
    itensDisponiveis = outro.itensDisponiveis;
    probPerda = outro.probPerda;

    if (numItens > 0) {
        itens = new Item*[numItens];
        for (int i = 0; i < numItens; ++i) {
            itens[i] = outro.itens[i]->duplica();
        }
    }

    return *this;
}

Silo::~Silo() {
    libertaItens();
}

Maquina* Silo::duplica() const {
    return new Silo(*this);
}

void Silo::libertaItens() {
    for (int i = 0; i < numItens; ++i) {
        delete itens[i];
    }
    delete[] itens;
    itens = nullptr;
    numItens = 0;
    itensDisponiveis = 0;
}

Item* Silo::retiraMaisAntigo() {
    if (numItens == 0) {
        return nullptr;
    }

    Item* primeiro = itens[0];

    if (numItens == 1) {
        delete[] itens;
        itens = nullptr;
        numItens = 0;
    } else {
        Item** novo = new Item*[numItens - 1];
        for (int i = 1; i < numItens; ++i) {
            novo[i - 1] = itens[i];
        }
        delete[] itens;
        itens = novo;
        --numItens;
    }

    if (itensDisponiveis > 0) {
        --itensDisponiveis;
    }

    return primeiro;
}

bool Silo::aceitaItem(const Item* item) const {
    return item != nullptr;
}

bool Silo::recebeItem(Item* item) {
    if (!aceitaItem(item)) {
        return false;
    }

    Item** novo = new Item*[numItens + 1];
    for (int i = 0; i < numItens; ++i) {
        novo[i] = itens[i];
    }
    novo[numItens] = item;

    delete[] itens;
    itens = novo;
    ++numItens;
    defineRecebeuNesteInstante(true);

    return true;
}

bool Silo::melhora(int & creditos, std::string & msgErro) {
    if (probPerda <= 0) {
        msgErro = "O silo ja atingiu 0% de probabilidade de perda.";
        return false;
    }
    if (creditos < Settings::silo_melhoria_custo) {
        msgErro = "Creditos insuficientes para melhorar o silo (custo: " +
                  std::to_string(Settings::silo_melhoria_custo) + ").";
        return false;
    }
    creditos -= Settings::silo_melhoria_custo;
    probPerda -= Settings::silo_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

void Silo::preparaInstante() {
    Maquina::preparaInstante();
    itensDisponiveis = numItens;
}

void Silo::tentaEntregar(Fabrica & fabrica) {
    if (itensDisponiveis <= 0 || numItens == 0) {
        return;
    }

    Maquina* vizinha = fabrica.obtemMaquinaVizinha(getLinha(), getColuna(), getDirecaoSaida());
    if (vizinha != nullptr && vizinha->aceitaItem(itens[0])) {
        Item* itemAEntregar = retiraMaisAntigo();
        vizinha->recebeItem(itemAEntregar);
    }
}

void Silo::opera(Fabrica & fabrica) {
    if (numItens == 0 || probPerda <= 0) {
        return;
    }

    if (fabrica.sorteiaPercentagem() < probPerda) {
        Item* perdido = retiraMaisAntigo();
        if (perdido != nullptr) {
            std::ostringstream oss;
            oss << "silo perdeu " << perdido->getCaracter() << " em "
                << static_cast<char>('a' + getLinha())
                << static_cast<char>('a' + getColuna());
            fabrica.registaEvento(oss.str());
            delete perdido;
        }
    }
}

std::string Silo::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao() << " | Perda: " << probPerda << "% | Itens (" << numItens << "): ";
    if (numItens == 0) {
        oss << "vazio";
    } else {
        for (int i = 0; i < numItens; ++i) {
            oss << itens[i]->getCaracter();
            if (i < numItens - 1) {
                oss << ", ";
            }
        }
    }
    return oss.str();
}

Lancador::Lancador(int lin, int col, char dirSaida)
    : Maquina(lin, col, dirSaida, Settings::lancador_custo),
      itemPorLancar(nullptr), progresso(0), probPerda(Settings::lancador_prob_perda) {}

Lancador::Lancador(const Lancador & outro)
    : Maquina(outro), itemPorLancar(nullptr), progresso(outro.progresso), probPerda(outro.probPerda) {
    if (outro.itemPorLancar != nullptr) {
        itemPorLancar = outro.itemPorLancar->duplica();
    }
}

Lancador & Lancador::operator=(const Lancador & outro) {
    if (this == &outro) {
        return *this;
    }
    delete itemPorLancar;
    itemPorLancar = nullptr;
    Maquina::operator=(outro);
    progresso = outro.progresso;
    probPerda = outro.probPerda;
    if (outro.itemPorLancar != nullptr) {
        itemPorLancar = outro.itemPorLancar->duplica();
    }
    return *this;
}

Lancador::~Lancador() {
    delete itemPorLancar;
}

Maquina* Lancador::duplica() const {
    return new Lancador(*this);
}

bool Lancador::aceitaItem(const Item* item) const {
    return item != nullptr && itemPorLancar == nullptr;
}

bool Lancador::recebeItem(Item* item) {
    if (!aceitaItem(item)) {
        return false;
    }
    itemPorLancar = item;
    progresso = 0;
    defineRecebeuNesteInstante(true);
    return true;
}

bool Lancador::melhora(int & creditos, std::string & msgErro) {
    if (probPerda <= 0) {
        msgErro = "O lancador ja atingiu 0% de probabilidade de perda.";
        return false;
    }
    if (creditos < Settings::lancador_melhoria_custo) {
        msgErro = "Creditos insuficientes para melhorar o lancador (custo: " +
                  std::to_string(Settings::lancador_melhoria_custo) + ").";
        return false;
    }
    creditos -= Settings::lancador_melhoria_custo;
    probPerda -= Settings::lancador_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

void Lancador::opera(Fabrica & fabrica) {
    if (itemPorLancar == nullptr) {
        return;
    }
    ++progresso;
    int duracao = calculaDuracao(Settings::lancador_recarga, fabrica);
    if (progresso < duracao) {
        return;
    }

    char ch = itemPorLancar->getCaracter();
    int valor = itemPorLancar->getValor();
    if (probPerda > 0 && fabrica.sorteiaPercentagem() < probPerda) {
        std::ostringstream oss;
        oss << "lancamento falhou (" << ch << ")";
        fabrica.registaEvento(oss.str());
    } else {
        fabrica.registaEnvioTerra(ch, valor);
        std::ostringstream oss;
        oss << "enviado " << ch << " (+" << valor << " creditos)";
        fabrica.registaEvento(oss.str());
    }

    delete itemPorLancar;
    itemPorLancar = nullptr;
    progresso = 0;
}

std::string Lancador::obtemDescricao() const {
    std::ostringstream oss;
    oss << Maquina::obtemDescricao() << " | Perda: " << probPerda << "% | ";
    if (itemPorLancar != nullptr) {
        oss << "A lancar: " << itemPorLancar->getCaracter() << " (progresso: " << progresso << ")";
    } else {
        oss << "Pronto a receber";
    }
    return oss.str();
}