#include "maquinas/Oficina.h"
#include "simulador/Fabrica.h"
#include "Settings.h"

Oficina::Oficina(int l, int c, Direcao dir)
    : Maquina(l, c, dir, Settings::oficina_custo, 'O'),
      placas(0), silicio(0), agua(0), restantes(0), instante_inicio(0),
      duracao(Settings::oficina_duracao), melhorias(0), kit(nullptr) {}

Oficina::~Oficina() {
    delete kit;
}

std::string Oficina::getNome() const {
    return "Oficina";
}

bool Oficina::temTudo() const {
    return placas >= Settings::oficina_receita_placas_ferro &&
           silicio >= Settings::oficina_receita_silicio_puro &&
           agua >= Settings::oficina_receita_agua;
}

bool Oficina::aceita(const Item& item) const {
    if (kit != nullptr) {
        return false;
    }
    if (dynamic_cast<const PlacaFerro*>(&item) != nullptr) {
        return placas < Settings::oficina_receita_placas_ferro;
    }
    if (dynamic_cast<const SilicioPuro*>(&item) != nullptr) {
        return silicio < Settings::oficina_receita_silicio_puro;
    }
    if (dynamic_cast<const Agua*>(&item) != nullptr) {
        return agua < Settings::oficina_receita_agua;
    }
    return false;
}

void Oficina::recebe(Item* item, int instante) {
    if (dynamic_cast<PlacaFerro*>(item) != nullptr) {
        placas++;
    } else if (dynamic_cast<SilicioPuro*>(item) != nullptr) {
        silicio++;
    } else if (dynamic_cast<Agua*>(item) != nullptr) {
        agua++;
    }
    delete item;
    if (temTudo()) {
        restantes = duracaoEfetiva(duracao);
        instante_inicio = instante;
    }
}

void Oficina::atua(Fabrica& fabrica) {
    if (kit != nullptr) {
        if (kit->getInstanteRecebido() < fabrica.getInstante()) {
            if (tentaEntregar(fabrica, kit)) {
                kit = nullptr;
            }
        }
        return;
    }

    if (!temTudo()) {
        return;
    }

    if (instante_inicio >= fabrica.getInstante()) {
        return;
    }

    // 4. Passou mais um instante de producao
    restantes--;
    if (restantes <= 0) {
        placas = 0;
        silicio = 0;
        agua = 0;
        kit = new KitHabitat();
        kit->setInstanteRecebido(fabrica.getInstante());
    }
}

int Oficina::getNumItens() const {
    int n = placas + silicio + agua;
    if (kit != nullptr) n++;
    return n;
}

std::string Oficina::getConteudo() const {
    if (kit != nullptr) {
        return "kit pronto por entregar";
    }
    if (temTudo()) {
        return "a produzir";
    }
    if (getNumItens() == 0) {
        return "vazia";
    }
    return std::to_string(getNumItens()) + (getNumItens() == 1 ? " ingrediente" : " ingredientes");
}

std::string Oficina::getDetalhes() const {
    std::string texto = "placas de ferro: " + std::to_string(placas) + "/" +
                        std::to_string(Settings::oficina_receita_placas_ferro) +
                        ", silicio puro: " + std::to_string(silicio) + "/" +
                        std::to_string(Settings::oficina_receita_silicio_puro) +
                        ", agua: " + std::to_string(agua) + "/" +
                        std::to_string(Settings::oficina_receita_agua) +
                        "; duracao: " + std::to_string(duracao) + "; ";

    if (kit != nullptr) {
        return texto + "kit pronto por entregar";
    }
    if (temTudo()) {
        return texto + "a produzir, faltam " + std::to_string(restantes) + " instantes";
    }
    return texto + "a aguardar ingredientes";
}

int Oficina::getCustoMelhoria() const {
    return Settings::oficina_melhoria_custo;
}

bool Oficina::podeMelhorar() const {
    return melhorias < Settings::oficina_melhoria_max &&
           duracao > Settings::maquina_duracao_minima;
}

void Oficina::melhora() {
    duracao -= Settings::oficina_melhoria_reducao_duracao;
    melhorias++;
}

Oficina::Oficina(const Oficina& outra)
    : Maquina(outra), placas(outra.placas), silicio(outra.silicio), agua(outra.agua),
      restantes(outra.restantes), instante_inicio(outra.instante_inicio),
      duracao(outra.duracao), melhorias(outra.melhorias), kit(nullptr) {
    if (outra.kit != nullptr) {
        kit = outra.kit->clone();
    }
}

Oficina* Oficina::clone() const {
    return new Oficina(*this);
}