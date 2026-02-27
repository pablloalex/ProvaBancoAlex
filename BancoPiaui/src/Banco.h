#ifndef BANCO_H
#define BANCO_H

#include <string>
#include <vector>
#include "Conta.h"
using namespace std;

class Banco {
private:
    string        nome;
    vector<Conta> contas;
    Conta*        ultimaContaAcessada;
    int           proximoNumero;

public:
    Banco(string n);

    void   abrirConta(string tipo, Titular tit, string senha, double limite);
    Conta* buscarConta(int numero);
    Conta* autenticar(int numero, string senha);
    void   listarContas();
    void   relatorio();

    string getNome() const;
};

#endif
