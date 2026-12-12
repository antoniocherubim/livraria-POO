#include <iostream>
#include <memory>

#include "livraria/livraria.h"
#include "interface/interface.h"

using namespace std;

int main() {
    Livraria livraria;
    livraria.carregarCSV();

    Interface interface(livraria);
    interface.executar();
    livraria.salvarCSV();

    return 0;
}
