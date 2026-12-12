#include "digital.h"
#include <iostream>

Digital::Digital(double preco) : Formato(preco) {}

bool Digital::verificarDisponibilidade(int) const {
    return true;
}

void Digital::baixarEstoque(int) {
    // Formatos digitais nao possuem estoque.
}

void Digital::reporEstoque(int) {
}

void Digital::entregar(
    string email,
    string /* endereco */,
    string nome
) const {
    cout << "Enviando " << getTipo()
         << " para " << nome
         << " pelo email " << email
         << endl;
}
