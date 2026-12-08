#include <cstdlib>
#include "maquinas/Silo.h"
#include "simulador/Fabrica.h"
#include "Settings.h"

Silo::Silo(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::silo_custo, 'S'),
      itens(nullptr), total(0), prob_perda(Settings::silo_prob_perda) {}

// Os itens que ainda estiverem no silo perdem-se
Silo::~Silo() {
    for (int i = 0; i < total; i++) {
        delete itens[i];
    }
    delete [] itens;
}

std::string Silo::getNome() const {
    return "Silo";
}

void Silo::acrescenta(Item* item) {
    Item** novo = new Item*[total + 1];

    for (int i = 0; i < total; i++) {
        novo[i] = itens[i];
    }
    novo[total] = item;

    delete [] itens;
    itens = novo;
    total++;
}

Item* Silo::retiraMaisAntigo() {
    if (total == 0) {
        return nullptr;
    }

    Item* maisAntigo = itens[0];

    if (total == 1) {
        delete [] itens;
        itens = nullptr;
    } else {
        Item** novo = new Item*[total - 1];
        for (int i = 1; i < total - 1; i++) {
             novo[i - 1] = itens[i];
        }
        delete [] itens;
        itens = novo;
    }
    total--;
    return maisAntigo;
}

bool Silo::aceita(const Item&) const {
    return true;   // sem limite de capacidade, aceita qualquer item
}

void Silo::recebe(Item* item, int instante) {
    item->setInstanteRecebido(instante);
    acrescenta(item);
}

void Silo::atua(Fabrica& fabrica) {
    if (total == 0) {
        return;
    }

    if (std::rand() % 100 < prob_perda) {
        delete retiraMaisAntigo();
        fabrica.regista("silo em " + Fabrica::posicaoParaTexto(getLinha(), getColuna()) + " perdeu item");

        if (total == 0) {
            return;
        }
    }

    if (itens[0]->getInstanteRecebido() >= fabrica.getInstante()) {
        return;
    }

    if (tentaEntregar(fabrica, itens[0])) {
        retiraMaisAntigo();
    }
}

int Silo::getNumItens() const {
    return total;
}

std::string Silo::getConteudo() const {
    if (total == 0) {
        return "vazio";
    }
    return std::to_string(total) + (total == 1 ? " item" : " itens");
}

std::string Silo::getDetalhes() const {
    std::string texto = "probabilidade de perda: " + std::to_string(prob_perda) + "%; itens (do mais antigo): ";

    if (total == 0) {
        return texto + "nenhum";
    }

    for (int i = 0; i < total; ++i) {
        texto += itens[i]->getCaracter();
        if (i + 1 < total) {
            texto += ' ';
        }
    }
    return texto;
}

int Silo::getProbPerda() const {
    return prob_perda;
}


int Silo::getCustoMelhoria() const {
    return Settings::silo_melhoria_custo;
}

bool Silo::podeMelhorar() const {
    return prob_perda > 0;
}

void Silo::melhora() {
    prob_perda -= Settings::silo_melhoria_reducao_prob;
    if (prob_perda < 0) {
        prob_perda = 0;
    }
}

Silo::Silo(const Silo& outra)
    : Maquina(outra), itens(nullptr), total(outra.total), prob_perda(outra.prob_perda) {
    if (total > 0) {
        itens = new Item*[total];
        for (int i = 0; i < total; ++i) {
            itens[i] = outra.itens[i]->clone();
        }
    }
}

Silo* Silo::clone() const {
    return new Silo(*this);
}
