#ifndef TITULAR_H
#define TITULAR_H

#include <string>
#include "Endereco.h"
using namespace std;

class Titular {
private:
    string   nome;
    string   cpf;
    int      idade;
    Endereco endereco;

public:
    Titular();
    Titular(string n, string c, int i, Endereco end);

    string getNome()  const;
    string getCpf()   const;
    int    getIdade() const;

    void exibirInfo() const;
};

#endif
