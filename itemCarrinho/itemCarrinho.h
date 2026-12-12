#ifndef ITEMCARRINHO_H
#define ITEMCARRINHO_H

#include "../formato/formato.h"
#include <string>
#include <memory>

using namespace std;

class ItemCarrinho {
    private:
        string titulo;
        shared_ptr<Formato> formato;
        int quantidade;
        
    public:
        ItemCarrinho(string titulo, shared_ptr<Formato> formato, int quantidade);
        int getQuantidade() const;
        shared_ptr<Formato> getFormato() const;
        double calcularSubtotal() const;
        bool verificarDisponibilidade() const;
        void baixarEstoque();
        void entregar(string email, string endereco, string nome) const;
        void exibir() const;
};

#endif