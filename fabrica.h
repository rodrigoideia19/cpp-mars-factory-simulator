//
// Created by rodri on 24/10/2026.
//

#ifndef TRABALHOPRATICOPOO2627_FABRICA_H
#define TRABALHOPRATICOPOO2627_FABRICA_H

#include <map>
#include <string>
#include <vector>
#include "Settings.h"
#include "posicao.h"
#include "Ecra.h"
#include "maquina.h"
#include "engenheiro.h"

class Fabrica {
public:
    Fabrica(int nl, int nc);
    Fabrica(const std::string & nomeFicheiro);
    Fabrica(const Fabrica & outra);
    Fabrica & operator=(const Fabrica & outra);
    ~Fabrica();

    bool isValida() const { return valida; }

    void desenhaNoEcra(Ecra & ecra) const;
    std::string obtemInfoPosicao(const std::string & lc, int raio = 0) const;
    std::string obtemEstado() const;

    bool compraMaquina(char tipo, const std::string & lc, char dir, std::string & msgErro);
    bool vendeMaquina(const std::string & lc, std::string & msgErro);
    bool rodaMaquina(const std::string & lc, char novaDir, std::string & msgErro);
    bool melhoraMaquina(const std::string & lc, std::string & msgErro);

    bool contrataEngenheiro(const std::string & nome, std::string & msgErro);
    bool atribuiEngenheiro(int id, const std::string & lc, std::string & msgErro);
    bool despedeEngenheiro(int id, std::string & msgErro);

    void avancaInstante();

    Maquina* obtemMaquinaEm(int lin, int col) const;
    Maquina* obtemMaquinaVizinha(int lin, int col, char dir) const;
    int contaEngenheirosNaMaquina(const Maquina* m) const;

    bool ehDeposito(int lin, int col) const;
    bool retiraDoDeposito(int lin, int col, char & tipoDeposito, bool & esgotou);
    void registaEnvioTerra(char caracterItem, int valor);

    int sorteiaPercentagem() const;
    void registaEvento(const std::string & evento);

    int getNumLinhas() const { return numLinhas; }
    int getNumColunas() const { return numColunas; }
    int getCreditos() const { return creditos; }
    int getInstante() const { return instanteAtual; }

private:
    int numLinhas;
    int numColunas;
    int creditos;
    int instanteAtual;
    bool valida;

    Posicao grelha[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    std::vector<Maquina*> maquinas;
    std::vector<Engenheiro*> engenheiros;
    std::vector<std::string> resumoUltimoInstante;
    std::map<char, int> itensEnviados;

    void libertaRecursos();
    void copiaDe(const Fabrica & outra);
    void libertaEngenheiros();
    void verificaAbandonoEngenheiros();
    Engenheiro* procuraEngenheiro(int id) const;

    void inicializaTerrenoAleatorio();
    void colocaTerrenoAleatorio(int quantidade, char tipo);
    bool carregaDeFicheiro(const std::string & nomeFicheiro);
    bool converteCoordenadas(const std::string & lc, int & lin, int & col) const;
};

#endif //TRABALHOPRATICOPOO2627_FABRICA_H