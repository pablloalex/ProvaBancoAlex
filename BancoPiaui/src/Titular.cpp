#include "Titular.h"
#include <iostream>
using namespace std;

Titular::Titular() {
    nome  = "Sem nome";
    cpf   = "000.000.000-00";
    idade = 0;
}

Titular::Titular(string n, string c, int i, Endereco end) {
    nome     = n;
    cpf      = c;
    idade    = i;
    endereco = end;
}

string Titular::getNome()  const { return nome; }
string Titular::getCpf()   const { return cpf; }
int    Titular::getIdade() const { return idade; }

void Titular::exibirInfo() const {
    cout << "  Nome    : " << nome << "\n";
    cout << "  CPF     : " << cpf  << "\n";
    cout << "  Idade   : " << idade << " anos\n";
    cout << "  Cidade  : " << endereco.cidade << "/" << endereco.estado << "\n";
}
