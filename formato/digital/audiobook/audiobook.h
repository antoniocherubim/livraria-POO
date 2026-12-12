#pragma once

#include "../digital.h"
#include <string>

using namespace std;

class Audiobook : public Digital {
    
    public:
        Audiobook(double preco);
        string getTipo() const override;
};
