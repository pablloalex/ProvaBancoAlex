#include "Banco.h"
#include "Utils.h"
#include <iostream>
using namespace std;

Banco::Banco(string n) {
    nome                = n;
    proximoNumero       = 1001;
    ultimaContaAcessada = nullptr;
}

void Banco::abrirConta(string tipo, Titular tit, string senha, double limite) {
    if ((int)contas.size() >= LIMITE_CONTAS) {
        cout << "  Limite de " << LIMITE_CONTAS << " contas atingido.\n";
        return;
    }
    Conta nova(proximoNumero++, tipo, tit, senha, limite);
    contas.push_back(nova);
    cout << "  Conta aberta! Numero: " << (proximoNumero - 1) << "\n";
}

Conta* Banco::buscarConta(int numero) {
    for (int i = 0; i < (int)contas.size(); i++) {
        if (contas[i].getNumero() == numero) {
            ultimaContaAcessada = &contas[i];
            return &contas[i];
        }
    }
    return nullptr;
}

Conta* Banco::autenticar(int numero, string senha) {
    Conta* c = buscarConta(numero);
    if (c == nullptr)         { cout << "  Conta nao encontrada.\n"; return nullptr; }
    if (c->getSenha() != senha){ cout << "  Senha incorreta.\n";      return nullptr; }
    if (!c->isAtiva())         { cout << "  Conta inativa.\n";        return nullptr; }
    return c;
}

void Banco::listarContas() {
    if (contas.empty()) { cout << "  Nenhuma conta cadastrada.\n"; return; }

    exibirSeparador();
    cout << "  CONTAS DO " << nome << "\n";
    exibirSeparador();

    for (const Conta& c : contas)
        c.exibirResumo();

    exibirSeparador();
    cout << "  Total: " << contas.size() << " conta(s)\n";
}

void Banco::relatorio() {
    double totalSaldo = 0.0;
    int    ativas     = 0;
    int    inativas   = 0;

    int i = 0;
    while (i < (int)contas.size()) {
        if (contas[i].isAtiva()) {
            totalSaldo += contas[i].getSaldo();
            ativas++;
        } else {
            inativas++;
        }
        i++;
    }

    double imposto = calcularImposto(totalSaldo, 0.015);

    cout << "\n  ==============================\n";
    cout << "  RELATORIO - " << nome << "\n";
    cout << "  ------------------------------\n";
    cout << "  Contas ativas   : " << ativas   << "\n";
    cout << "  Contas inativas : " << inativas << "\n";
    cout << "  Saldo total     : " << formatarDinheiro(totalSaldo) << "\n";
    cout << "  Imposto (1.5%)  : " << formatarDinheiro(imposto)    << "\n";
    cout << "  ==============================\n";

    if (ultimaContaAcessada != nullptr) {
        cout << "  Ultima conta acessada: "
             << ultimaContaAcessada->getNumero() << " - "
             << ultimaContaAcessada->getTitular().getNome() << "\n";
    }
}

string Banco::getNome() const { return nome; }
