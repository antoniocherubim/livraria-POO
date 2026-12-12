#ifndef DIGITAL_H
#define DIGITAL_H

#include "../formato.h"

class Digital : public Formato {
    public:
        Digital(double preco);
        bool verificarDisponibilidade(int quantidade) const override;
        void baixarEstoque(int quantidade) override;
        void reporEstoque(int quantidade) override;
        void entregar(string email, string endereco, string nome) const override;
};

#endif
