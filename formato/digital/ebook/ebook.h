#ifndef EBOOK_H
#define EBOOK_H
#include "../../formato.h"
#include "../digital.h"
#include <string>

class Ebook : public Digital {
    
    public:
        Ebook(double preco);
        string getTipo() const override;
};
#endif
