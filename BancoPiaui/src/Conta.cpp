#include "Conta.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

Conta::Conta(int num, string t, Titular tit, string sen, double limCheque) {
    numero          = num;
    tipo            = t;
    titular         = tit;
    senha           = sen;
    saldo           = 0.0;
    limite          = limCheque;
    ativa           = true;
    totalTransacoes = 0;
}

int     Conta::getNumero() const { return numero; }
double  Conta::getSaldo()  const { return saldo;  }
bool    Conta::isAtiva()   const { return ativa;  }
string  Conta::getTipo()   const { return tipo;   }
string  Conta::getSenha()  const { return senha;  }
Titular Conta::getTitular()const { return titular; }

void Conta::registrarTransacao(string descricao) {
    if (totalTransacoes < 50) {
        historico[totalTransacoes] = descricao;
        totalTransacoes++;
    } else {
        cout << "  Historico cheio.\n";
    }
}

bool Conta::depositar(double valor) {
    if (!ativa)    { cout << "  Conta inativa.\n";  return false; }
    if (valor <= 0){ cout << "  Valor invalido.\n"; return false; }
    saldo += valor;
    registrarTransacao("Deposito: R$ " + to_string(valor));
    return true;
}

bool Conta::sacar(double valor) {
    if (!ativa)    { cout << "  Conta inativa.\n";  return false; }
    if (valor <= 0){ cout << "  Valor invalido.\n"; return false; }

    double saldoDisponivel = saldo + limite;
    if (valor > saldoDisponivel) {
        cout << "  Saldo insuficiente.\n";
        return false;
    }

    saldo -= valor;

    if (saldo < 0)
        cout << "  Usando limite do cheque especial!\n";

    registrarTransacao("Saque: R$ " + to_string(valor));
    return true;
}

bool Conta::transferir(Conta& destino, double valor) {
    if (sacar(valor)) {
        destino.depositar(valor);
        registrarTransacao("Transferencia enviada: R$ " + to_string(valor));
        destino.registrarTransacao("Transferencia recebida: R$ " + to_string(valor));
        return true;
    }
    return false;
}

void Conta::exibirExtrato() const {
    cout << "\n  ==============================\n";
    cout << "  EXTRATO - Conta " << numero << " (" << tipo << ")\n";
    cout << "  Titular: " << titular.getNome() << "\n";
    cout << "  Saldo  : " << formatarDinheiro(saldo) << "\n";
    cout << "  Limite : " << formatarDinheiro(limite) << "\n";
    cout << "  Status : " << (ativa ? "Ativa" : "Inativa") << "\n";
    cout << "  ------------------------------\n";
    cout << "  HISTORICO:\n";

    if (totalTransacoes == 0) {
        cout << "  Nenhuma transacao registrada.\n";
    } else {
        for (int i = 0; i < totalTransacoes; i++) {
            cout << "  [" << (i + 1) << "] " << historico[i] << "\n";
        }
    }
    cout << "  ==============================\n";
}

void Conta::exibirResumo() const {
    cout << "  [" << numero << "] "
         << left << setw(20) << titular.getNome()
         << " | " << setw(10) << tipo
         << " | " << formatarDinheiro(saldo)
         << " | " << (ativa ? "Ativa" : "Inativa") << "\n";
}

void Conta::encerrar() { ativa = false; }
