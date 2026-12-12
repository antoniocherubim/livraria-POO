#ifndef FORMATO_H
#define FORMATO_H

#include <string>

using namespace std;

class Formato {
    private:
        double preco;
    
    public:
        Formato(double preco);
        double getPreco() const;
        void setPreco(double preco);
        virtual string getTipo() const = 0;
        virtual bool verificarDisponibilidade(int quantidade) const = 0;
        virtual void baixarEstoque(int quantidade) = 0;
        virtual void reporEstoque(int quantidade) = 0;
        virtual void entregar(string email, string endereco, string nome) const = 0;
        virtual ~Formato() = default;
};
#endif
