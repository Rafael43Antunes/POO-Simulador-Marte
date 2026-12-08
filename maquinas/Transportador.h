#ifndef PROJETO_TRANSPORTADOR_H
#define PROJETO_TRANSPORTADOR_H

#include "maquinas/Maquina.h"

class Transportador : public Maquina {
private:
    Item* item;
public:
    Transportador(int l, int c, Direcao dir);
    ~Transportador() override;

    std::string getNome() const override;
    char getCaracterVisual() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;

    Transportador(const Transportador& outra);
    Transportador& operator=(const Transportador&) = delete;
    Transportador* clone() const override;
};

#endif //PROJETO_TRANSPORTADOR_H