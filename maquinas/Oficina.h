#ifndef PROJETO_OFICINA_H
#define PROJETO_OFICINA_H

#include "maquinas/Maquina.h"

class Oficina : public Maquina {
private:
    int placas;
    int silicio;
    int agua;
    int restantes;
    int instante_inicio;
    int duracao;
    int melhorias;
    KitHabitat* kit;       

    bool temTudo() const;

public:
    Oficina(int l, int c, Direcao dir);
    ~Oficina() override;

    std::string getNome() const override;

    bool aceita(const Item& item) const override;
    void recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;

    int getNumItens() const override;
    std::string getConteudo() const override;
    std::string getDetalhes() const override;

    int getCustoMelhoria() const override;
    bool podeMelhorar() const override;
    void melhora() override;
};

#endif //PROJETO_OFICINA_H