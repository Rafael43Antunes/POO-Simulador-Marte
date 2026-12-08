//
// Created by rafao on 08/12/2026.
//
#ifndef PROJETO_ENGENHEIRO_H
#define PROJETO_ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
private:
    int id;
    std::string nome;
    Maquina* maquina;

public:
    Engenheiro(int id_engenheiro, const std::string& nome_engenheiro);

    int getId() const;
    std::string getNome() const;
    Maquina* getMaquina() const;
    void setMaquina(Maquina* nova);
    bool estaLivre() const;
};

#endif //PROJETO_ENGENHEIRO_H
