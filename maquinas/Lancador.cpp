#include <cstdlib>
#include "maquinas/Lancador.h"
#include "simulador/Fabrica.h"
#include "Settings.h"

Lancador::Lancador(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::lancador_custo, 'L'),
      item(nullptr), recarga(0), prob_perda(Settings::lancador_prob_perda) {}

Lancador::~Lancador() {
    delete item;
}

std::string Lancador::getNome() const {
    return "Lancador";
}

bool Lancador::aceita(const Item&) const {
    return item == nullptr;
}

void Lancador::recebe(Item* novo, int instante) {
    novo->setInstanteRecebido(instante);
    item = novo;
}

void Lancador::atua(Fabrica& fabrica) {
    if (recarga > 0) {
        recarga--;
    }

    if (item == nullptr) {
        return;
    }

    if (item->getInstanteRecebido() >= fabrica.getInstante()) {
        return;
    }

    if (recarga > 0) {
        return;
    }

    // Dispara
    if (std::rand() % 100 < prob_perda) {
        fabrica.regista("lancador em " + Fabrica::posicaoParaTexto(getLinha(), getColuna()) + " perdeu item");
    } else {
        int valor = item->getValor();
        fabrica.alteraCreditos(valor);
        fabrica.registaEnvio(item->getNome());
        fabrica.regista(std::string("enviado ") + item->getCaracter() +
                        " (+" + std::to_string(valor) + " creditos)");
    }

    delete item;
    item = nullptr;
    recarga = duracaoEfetiva(Settings::lancador_recarga);
}

int Lancador::getNumItens() const {
    if (item == nullptr) {
        return 0;
    }
    return 1;
}

std::string Lancador::getConteudo() const {
    if (item == nullptr) {
        return "vazio";
    }
    return item->getNome();
}

std::string Lancador::getDetalhes() const {
    std::string texto = "probabilidade de perda: " + std::to_string(prob_perda) + "%; recarga: " +
                        std::to_string(recarga) + " instantes; ";
    if (item == nullptr) {
        return texto + "sem item por lancar";
    }
    return texto + "item por lancar: " + item->getNome();
}

int Lancador::getCustoMelhoria() const {
    return Settings::lancador_melhoria_custo;
}

bool Lancador::podeMelhorar() const {
    return prob_perda > 0;
}

void Lancador::melhora() {
    prob_perda -= Settings::lancador_melhoria_reducao_prob;
    if (prob_perda < 0) {
        prob_perda = 0;
    }
}

Lancador::Lancador(const Lancador& outra)
    : Maquina(outra), item(nullptr), recarga(outra.recarga), prob_perda(outra.prob_perda) {
    if (outra.item != nullptr) {
        item = outra.item->clone();
    }
}

Lancador* Lancador::clone() const {
    return new Lancador(*this);
}