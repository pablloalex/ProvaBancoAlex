#include "Utils.h"
#include <iostream>
#include <cstdio>
using namespace std;

void exibirSeparador() {
    cout << "  ==============================\n";
}

double calcularImposto(double valor, double taxa) {
    return valor * taxa;
}

string formatarDinheiro(double valor) {
    char buffer[30];
    sprintf(buffer, "R$ %10.2f", valor);
    return string(buffer);
}

bool senhaValida(const string& senha) {
    if (senha.length() < 4) return false;
    for (int i = 0; i < (int)senha.length(); i++) {
        if (!isdigit(senha[i])) return false;
    }
    return true;
}

void exibirMenu() {
    cout << "\n╔════════════════════════════════╗\n";
    cout << "║        BANCO PIAUÍ " << VERSAO_SISTEMA << "         ║\n";
    cout << "╠════════════════════════════════╣\n";
    cout << "║   1. Abrir Conta               ║\n";
    cout << "║   2. Depositar                 ║\n";
    cout << "║   3. Sacar                     ║\n";
    cout << "║   4. Transferir                ║\n";
    cout << "║   5. Ver Extrato               ║\n";
    cout << "║   6. Listar Contas             ║\n";
    cout << "║   7. Encerrar Conta            ║\n";
    cout << "║   8. Relatorio Financeiro      ║\n";
    cout << "║   0. Sair                      ║\n";
    cout << "╠════════════════════════════════╣\n";
    cout << "║   Escolha:                     ║\n";
    cout << "╚════════════════════════════════╝\n";
    cout << "  Opção: ";
}
