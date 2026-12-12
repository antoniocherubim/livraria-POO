#ifndef INTERFACE_H
#define INTERFACE_H

#include "../livraria/livraria.h"

using namespace std;

class Interface {
    private:
        Livraria& livraria;
        void menuLivros();
        void menuClientes();
        void menuCompras();

    public:
        Interface(Livraria& livraria);
        void executar();
};

#endif