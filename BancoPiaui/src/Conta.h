#ifndef CONTA_H
#define CONTA_H

#include <string>
#include "Titular.h"
using namespace std;

class Conta {
private:
    int     numero;
    double  saldo;
    double  limite;
    bool    ativa;
    string  tipo;
    string  senha;
    Titular titular;
    string  historico[50];
    int     totalTransacoes;

public:
    Conta(int num, string t, Titular tit, string sen, double limCheque);

    int     getNumero() const;
    double  getSaldo()  const;
    bool    isAtiva()   const;
    string  getTipo()   const;
    string  getSenha()  const;
    Titular getTitular()const;

    void registrarTransacao(string descricao);
    bool depositar(double valor);
    bool sacar(double valor);
    bool transferir(Conta& destino, double valor);

    void exibirExtrato() const;
    void exibirResumo()  const;
    void encerrar();
};

#endif
