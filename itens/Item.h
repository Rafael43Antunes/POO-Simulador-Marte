#ifndef PROJETO_ITEM_H
#define PROJETO_ITEM_H

#include <string>

class ProdutoRefinado;

class Item {
private:
    int instante_recebido;

public:
    Item();
    virtual ~Item();

    virtual std::string getNome() const = 0;
    virtual char getCaracter() const = 0;
    virtual int getValor() const = 0;
    virtual Item* clone() const = 0;

    int getInstanteRecebido() const;
    void setInstanteRecebido(int instante);
};


class MateriaPrima : public Item {
public:
    virtual ProdutoRefinado* refina() const = 0;

    MateriaPrima* clone() const override = 0;
};

class ProdutoRefinado : public Item {
public:
    ProdutoRefinado* clone() const override = 0;
};

class MinerioFerro : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;

    MinerioFerro* clone() const override;
};

class SilicioBruto : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;

    SilicioBruto* clone() const override;
};

class Gelo : public MateriaPrima {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;
    ProdutoRefinado* refina() const override;

    Gelo* clone() const override;
};

class PlacaFerro : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;

    PlacaFerro* clone() const override;
};

class SilicioPuro : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;

    SilicioPuro* clone() const override;
};

class Agua : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;

    Agua* clone() const override;
};

class KitHabitat : public ProdutoRefinado {
public:
    std::string getNome() const override;
    char getCaracter() const override;
    int getValor() const override;

    KitHabitat* clone() const override;
};

#endif //PROJETO_ITEM_H