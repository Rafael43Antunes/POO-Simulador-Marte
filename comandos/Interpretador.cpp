// Interpretador.cpp
#include <iostream>
#include <sstream>
#include "comandos/Interpretador.h"
#include "comandos/ComandoFim.h"
#include "comandos/ComandoFabrica.h"
#include "comandos/ComandoCarrega.h"
#include "comandos/ComandoLposicao.h"
#include "comandos/ComandoAvanca.h"
#include "comandos/ComandoCompra.h"
#include "comandos/ComandoVende.h"
#include "comandos/ComandoRoda.h"
#include "comandos/ComandoEstado.h"
#include "comandos/ComandoAjuda.h"
#include "comandos/ComandoExecuta.h"
#include "comandos/ComandoContrata.h"
#include "comandos/ComandoAtribui.h"
#include "comandos/ComandoDespede.h"
#include "comandos/ComandoMelhora.h"
#include "comandos/ComandoGrava.h"
#include "comandos/ComandoRecupera.h"

Comando* Interpretador::cria(const std::string& nome) {
    if (nome == "fim")
        return new ComandoFim();
    if (nome == "fabrica")
        return new ComandoFabrica();
    if (nome == "carrega")
        return new ComandoCarrega();
    if (nome == "lposicao")
        return new ComandoLposicao();
    if (nome == "avanca")
        return new ComandoAvanca();
    if (nome == "compra")
        return new ComandoCompra();
    if (nome == "vende")
        return new ComandoVende();
    if (nome == "roda")
        return new ComandoRoda();
    if (nome == "estado")
        return new ComandoEstado();
    if (nome == "ajuda")
        return new ComandoAjuda();
    if (nome == "executa")
        return new ComandoExecuta();
    if (nome == "contrata")
        return new ComandoContrata();
    if (nome == "atribui")
        return new ComandoAtribui();
    if (nome == "despede")
        return new ComandoDespede();
    if (nome == "melhora")
        return new ComandoMelhora();
    if (nome == "grava")
        return new ComandoGrava();
    if (nome == "recupera")
        return new ComandoRecupera();
    return nullptr;
}

std::vector<std::string> Interpretador::nomes() {
    return {"ajuda", "fabrica", "carrega", "avanca", "compra", "vende",
            "roda", "estado", "lposicao", "executa", "fim", "contrata", "executa", "atribui",  "despede",  "melhora",
               "grava", "recupera"};
}

void Interpretador::processa(Simulador& sim, const std::string& linha) {
    std::istringstream iss(linha);
    std::string nome;
    iss >> nome;

    if (nome.empty()) return;

    Comando* cmd = cria(nome);
    if (cmd == nullptr) {
        std::cout << "Comando nao reconhecido: " << nome << ". Use 'ajuda' para ver a lista.\n";
        return;
    }

    cmd->executa(sim, iss);
    delete cmd;
}