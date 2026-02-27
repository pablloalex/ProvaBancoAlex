#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

#define LIMITE_CONTAS  10
#define VERSAO_SISTEMA "1.0"

void   exibirMenu();
void   exibirSeparador();
double calcularImposto(double valor, double taxa);
string formatarDinheiro(double valor);
bool   senhaValida(const string& senha);

#endif
