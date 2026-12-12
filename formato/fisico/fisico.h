#ifndef FISICO_H
#define FISICO_H

#include <string>
#include "../formato.h"

using namespace std;

class Fisico : public Formato {
    private:
        int estoque;

    public:
        Fisico(int estoque, double preco);
        
        int getEstoque() const;
        void reporEstoque(int quantidade);

        string getTipo() const override;
        bool verificarDisponibilidade(int quantidade) const override;
        void baixarEstoque(int quantidade) override;
        void entregar(string email, string endereco, string nome) const override;

};

#endif
