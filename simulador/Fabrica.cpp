#include <cstdlib>
#include <fstream>
#include <cstddef>

#include "simulador/Fabrica.h"
#include "maquinas/Maquina.h"
#include "Settings.h"
#include "simulador/Engenheiro.h"

namespace {
    int limita(int valor, int maximo) {
        if (valor < 1) return 1;
        if (valor > maximo) return maximo;
        return valor;
    }
}

Fabrica::Fabrica(int num_linhas, int num_colunas)
    : Fabrica(limita(num_linhas, Settings::fabrica_max_linhas),
              limita(num_colunas, Settings::fabrica_max_colunas), true) {}

Fabrica::Fabrica(int num_linhas, int num_colunas, bool aleatoria)
    : linhas(num_linhas), colunas(num_colunas),
      mapa(new Terreno*[num_linhas * num_colunas]),
      maquinas(new Maquina*[num_linhas * num_colunas]),
      creditos(Settings::fabrica_creditos_iniciais), instante(0), num_maquinas(0), proximo_id(1) {
    inicializaSolo();

    for (int i = 0; i < num_linhas * num_colunas; ++i) {
        maquinas[i] = nullptr;
    }

    if (aleatoria) {
        espalhaCrateras(Settings::fabrica_num_crateras);
        espalhaDepositos(Settings::fabrica_num_depositos_ferro, '%');
        espalhaDepositos(Settings::fabrica_num_depositos_silicio, '$');
        espalhaDepositos(Settings::fabrica_num_depositos_gelo, '~');
    }
}

Fabrica::~Fabrica() {
    for (Engenheiro* e : engenheiros) {
        delete e;
    }

    int total_posicoes = linhas * colunas;
    for (int i = 0; i < total_posicoes; ++i) {
        delete maquinas[i];
        delete mapa[i];
    }
    delete[] maquinas;
    delete[] mapa;
}

bool Fabrica::dimensoesValidas(int num_linhas, int num_colunas) {
    return num_linhas >= 1 && num_linhas <= Settings::fabrica_max_linhas &&
           num_colunas >= 1 && num_colunas <= Settings::fabrica_max_colunas;
}

int Fabrica::getLinhas() const {
    return linhas;
}

int Fabrica::getColunas() const {
    return colunas;
}

int Fabrica::getCreditos() const {
    return creditos;
}

int Fabrica::getInstante() const {
    return instante;
}

int Fabrica::getNumMaquinas() const {
    return num_maquinas;
}

void Fabrica::alteraCreditos(int variacao) {
    creditos += variacao;
}

std::string Fabrica::posicaoParaTexto(int l, int c) {
    std::string texto;
    texto += static_cast<char>('a' + l);
    texto += static_cast<char>('a' + c);
    return texto;
}

void Fabrica::inicializaSolo() {
    int total_posicoes = linhas * colunas;
    for (int i = 0; i < total_posicoes; ++i) {
        mapa[i] = new Solo();
    }
}

int Fabrica::contaSolosLivres() const {
    int livres = 0;
    int total_posicoes = linhas * colunas;
    for (int i = 0; i < total_posicoes; ++i) {
        if (mapa[i]->isSolo()) {
            livres++;
        }
    }
    return livres;
}

void Fabrica::espalhaCrateras(int num_crateras) {
    int livres = contaSolosLivres();
    if (num_crateras > livres) num_crateras = livres;

    int colocadas = 0;
    while (colocadas < num_crateras) {
        int r_linha = rand() % linhas;
        int r_coluna = rand() % colunas;

        if (mapa[(r_linha * colunas) + r_coluna]->isSolo()) {
            defineTerreno(r_linha, r_coluna, '#');
            colocadas++;
        }
    }
}

void Fabrica::espalhaDepositos(int num_depositos, char tipo) {
    int livres = contaSolosLivres();
    if (num_depositos > livres) num_depositos = livres;

    int colocados = 0;
    while (colocados < num_depositos) {
        int r_linha = rand() % linhas;
        int r_coluna = rand() % colunas;

        if (mapa[(r_linha * colunas) + r_coluna]->isSolo()) {
            defineTerreno(r_linha, r_coluna, tipo);
            colocados++;
        }
    }
}

bool Fabrica::defineTerreno(int l, int c, char simbolo) {
    Terreno* novo = nullptr;

    if (simbolo == '.') {
        return true;                     // ja e solo
    }
    else if (simbolo == '#') {
        novo = new Cratera();
    }
    else if (simbolo == '%' || simbolo == '$' || simbolo == '~') {
        int quantidade = Settings::deposito_quantidade_min +
            (rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1));
        novo = new Deposito(simbolo, quantidade);
    }
    else {
        return false;
    }

    int indice = (l * colunas) + c;
    delete mapa[indice];
    mapa[indice] = novo;
    return true;
}

Fabrica* Fabrica::carrega(const std::string& nome_ficheiro) {
    std::ifstream ficheiro(nome_ficheiro);
    if (!ficheiro.is_open()) return nullptr;

    int nl = 0, nc = 0;
    if (!(ficheiro >> nl >> nc) || !dimensoesValidas(nl, nc)) return nullptr;

    std::string linha;
    std::getline(ficheiro, linha);       // resto da 1a linha: so pode ter espacos
    if (linha.find_first_not_of(" \t\r") != std::string::npos) return nullptr;

    Fabrica* f = new Fabrica(nl, nc, false);

    bool valido = true;
    for (int l = 0; l < nl && valido; ++l) {
        valido = static_cast<bool>(std::getline(ficheiro, linha));

        if (valido) {
            if (!linha.empty() && linha.back() == '\r') linha.pop_back();   // ficheiros do Windows
            valido = (static_cast<int>(linha.size()) == nc);
        }

        for (int c = 0; c < nc && valido; ++c) {
            valido = f->defineTerreno(l, c, linha[static_cast<std::size_t>(c)]);
        }
    }

    if (!valido) {
        delete f;
        return nullptr;
    }
    return f;
}

Terreno* Fabrica::getTerreno(int l, int c) const {
    if (l < 0 || l >= linhas || c < 0 || c >= colunas) {
        return nullptr;
    }
    return mapa[(l * colunas) + c];
}

Maquina* Fabrica::getMaquina(int l, int c) const {
    if (l < 0 || l >= linhas || c < 0 || c >= colunas) {
        return nullptr;
    }
    return maquinas[(l * colunas) + c];
}

bool Fabrica::colocaMaquina(Maquina* maquina) {
    int l = maquina->getLinha();
    int c = maquina->getColuna();

    Terreno* terreno = getTerreno(l, c);
    if (terreno == nullptr || !terreno->aceitaMaquinas() || getMaquina(l, c) != nullptr) {
        return false;
    }

    maquinas[(l * colunas) + c] = maquina;
    num_maquinas++;
    return true;
}

bool Fabrica::removeMaquina(int l, int c) {
    if (getMaquina(l, c) == nullptr) {
        return false;
    }

    int indice = (l * colunas) + c;
    Maquina* vendida = maquinas[indice];
    for (Engenheiro* e : engenheiros) {
        if (e->getMaquina() == vendida) {
            e->setMaquina(nullptr);
        }
    }
    delete vendida;
    maquinas[indice] = nullptr;
    num_maquinas--;
    return true;
}

void Fabrica::esgotaDeposito(int l, int c) {
    if (getTerreno(l, c) == nullptr) {
        return;
    }

    int indice = (l * colunas) + c;
    delete mapa[indice];
    mapa[indice] = new Solo();

    regista("deposito esgotado em " + posicaoParaTexto(l, c));
}


void Fabrica::avancaInstante() {
    eventos.clear();
    instante++;

    for (int l = 0; l < linhas; ++l) {
        for (int c = 0; c < colunas; ++c) {
            Maquina* m = maquinas[(l * colunas) + c];
            if (m != nullptr) {
                m->atua(*this);
            }
        }
    }

    pagaSalarios();
}

void Fabrica::regista(const std::string& evento) {
    eventos.push_back(evento);
}

const std::vector<std::string>& Fabrica::getEventos() const {
    return eventos;
}

void Fabrica::desenha(Ecra& ecra) const {
    int offset_linha = 2;
    int offset_coluna = 2;

    ecra.posicionaCursor(offset_linha - 1, offset_coluna + 1);
    for (int j = 0; j < colunas; ++j) {
        ecra.escreveCaracter(static_cast<char>('A' + j));
    }

    ecra.desenhaMoldura(offset_linha, offset_coluna, linhas + 2, colunas + 2);

    for (int l = 0; l < linhas; ++l) {
        ecra.posicionaCursor(offset_linha + 1 + l, offset_coluna - 1);
        ecra.escreveCaracter(static_cast<char>('A' + l));

        ecra.posicionaCursor(offset_linha + 1 + l, offset_coluna + 1);
        for (int c = 0; c < colunas; ++c) {
            Maquina* m = maquinas[(l * colunas) + c];
            if (m != nullptr) {
                ecra.escreveCaracter(m->getCaracterVisual());
            } else {
                ecra.escreveCaracter(mapa[(l * colunas) + c]->getCaracterVisual());
            }
        }
    }
}

int Fabrica::getNumEngenheiros() const {
    return static_cast<int>(engenheiros.size());
}

Engenheiro* Fabrica::getEngenheiro(int id) const {
    for (Engenheiro* e : engenheiros) {
        if (e->getId() == id) {
            return e;
        }
    }
    return nullptr;
}

Engenheiro* Fabrica::contrata(const std::string& nome) {
    Engenheiro* novo = new Engenheiro(proximo_id, nome);
    proximo_id++;
    engenheiros.push_back(novo);
    creditos -= Settings::engenheiro_custo_contratacao;
    return novo;
}

bool Fabrica::despede(int id) {
    for (std::size_t i = 0; i < engenheiros.size(); ++i) {
        if (engenheiros[i]->getId() == id) {
            Engenheiro* e = engenheiros[i];
            if (e->getMaquina() != nullptr) {
                e->getMaquina()->removeEngenheiro();
            }
            delete e;
            engenheiros.erase(engenheiros.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

bool Fabrica::atribui(int id, int l, int c) {
    Engenheiro* e = getEngenheiro(id);
    Maquina* m = getMaquina(l, c);
    if (e == nullptr || m == nullptr) {
        return false;
    }

    if (e->getMaquina() != nullptr) {
        e->getMaquina()->removeEngenheiro();
    }
    e->setMaquina(m);
    m->adicionaEngenheiro();
    return true;
}

void Fabrica::pagaSalarios() {
    if (engenheiros.empty()) {
        return;
    }

    creditos -= getNumEngenheiros() * Settings::engenheiro_salario;

    if (creditos <= 0) {
        while (!engenheiros.empty()) {
            despede(engenheiros.front()->getId());
        }
        regista("engenheiros saem (sem cred.)");
    }
}

void Fabrica::registaEnvio(const std::string& nome_item) {
    enviados[nome_item]++;
}

const std::map<std::string, int>& Fabrica::getEnviados() const {
    return enviados;
}

Engenheiro* Fabrica::getEngenheiroPorIndice(int indice) const {
    if (indice < 0 || indice >= getNumEngenheiros()) {
        return nullptr;
    }
    return engenheiros[static_cast<std::size_t>(indice)];
}

Fabrica::Fabrica(const Fabrica& outra)
    : linhas(outra.linhas), colunas(outra.colunas),
      mapa(new Terreno*[outra.linhas * outra.colunas]),
      maquinas(new Maquina*[outra.linhas * outra.colunas]),
      creditos(outra.creditos), instante(outra.instante), num_maquinas(outra.num_maquinas),
      proximo_id(outra.proximo_id), enviados(outra.enviados) {
    int total_posicoes = linhas * colunas;
    for (int i = 0; i < total_posicoes; ++i) {
        mapa[i] = outra.mapa[i]->clone();

        if (outra.maquinas[i] != nullptr) {
            maquinas[i] = outra.maquinas[i]->clone();
            maquinas[i]->removeTodosEngenheiros();
        } else {
            maquinas[i] = nullptr;
        }
    }

    for (Engenheiro* e : outra.engenheiros) {
        engenheiros.push_back(new Engenheiro(e->getId(), e->getNome()));
    }
}