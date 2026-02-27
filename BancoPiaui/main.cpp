#include <iostream>
#include <string>
#include "src/Banco.h"
#include "src/Utils.h"
using namespace std;

int main() {
    int    opcao     = 0;
    bool   rodando   = true;
    string nomeBanco = "Banco C++ S/A";

    Banco banco(nomeBanco);

    Endereco end1 = {"Rua das Flores, 10", "Fortaleza", "CE"};
    Endereco end2 = {"Av. Brasil, 200",    "Sao Paulo",  "SP"};
    Endereco end3 = {"Rua do Sol, 55",     "Recife",     "PE"};

    Titular t1("Maria Silva",  "111.222.333-44", 30, end1);
    Titular t2("Carlos Souza", "555.666.777-88", 45, end2);
    Titular t3("Beatriz Lima", "999.000.111-22", 28, end3);

    banco.abrirConta("Corrente", t1, "1234", 500.0);
    banco.abrirConta("Poupanca", t2, "5678", 0.0);
    banco.abrirConta("Corrente", t3, "4321", 300.0);

    do {
        exibirMenu();
        cin >> opcao;
        cin.ignore();

        switch (opcao) {

            case 1: {
                string nome, cpf, cidade, estado, rua, tipo, senha;
                int    idade;
                double limite;

                cout << "\n  -- NOVA CONTA --\n";
                cout << "  Nome     : "; getline(cin, nome);
                cout << "  CPF      : "; getline(cin, cpf);
                cout << "  Idade    : "; cin >> idade; cin.ignore();
                cout << "  Rua      : "; getline(cin, rua);
                cout << "  Cidade   : "; getline(cin, cidade);
                cout << "  Estado   : "; getline(cin, estado);
                cout << "  Tipo (Corrente/Poupanca): "; getline(cin, tipo);
                cout << "  Limite cheque especial  : "; cin >> limite; cin.ignore();

                do {
                    cout << "  Senha (4 digitos numericos): ";
                    getline(cin, senha);
                    if (!senhaValida(senha))
                        cout << "  Senha invalida! Use 4 digitos.\n";
                } while (!senhaValida(senha));

                Endereco end = {rua, cidade, estado};
                Titular  tit(nome, cpf, idade, end);
                banco.abrirConta(tipo, tit, senha, limite);
                break;
            }

            case 2: {
                int    num;
                double valor;
                string senha;

                cout << "\n  -- DEPOSITO --\n";
                cout << "  Numero da conta : "; cin >> num; cin.ignore();
                cout << "  Senha           : "; getline(cin, senha);

                Conta* c = banco.autenticar(num, senha);
                if (c != nullptr) {
                    cout << "  Valor           : R$ "; cin >> valor;
                    if (c->depositar(valor))
                        cout << "  Deposito de " << formatarDinheiro(valor) << " realizado!\n";
                }
                break;
            }

            case 3: {
                int    num;
                double valor;
                string senha;

                cout << "\n  -- SAQUE --\n";
                cout << "  Numero da conta : "; cin >> num; cin.ignore();
                cout << "  Senha           : "; getline(cin, senha);

                Conta* c = banco.autenticar(num, senha);
                if (c != nullptr) {
                    cout << "  Valor           : R$ "; cin >> valor;
                    if (c->sacar(valor))
                        cout << "  Saque de " << formatarDinheiro(valor) << " realizado!\n";
                }
                break;
            }

            case 4: {
                int    numOrig, numDest;
                double valor;
                string senha;

                cout << "\n  -- TRANSFERENCIA --\n";
                cout << "  Conta de origem  : "; cin >> numOrig; cin.ignore();
                cout << "  Senha            : "; getline(cin, senha);

                Conta* origem = banco.autenticar(numOrig, senha);
                if (origem != nullptr) {
                    cout << "  Conta de destino : "; cin >> numDest;
                    Conta* destino = banco.buscarConta(numDest);

                    if (destino == nullptr) {
                        cout << "  Conta destino nao encontrada.\n";
                    } else {
                        cout << "  Valor            : R$ "; cin >> valor;
                        if (origem->transferir(*destino, valor))
                            cout << "  Transferencia de " << formatarDinheiro(valor) << " realizada!\n";
                    }
                }
                break;
            }

            case 5: {
                int    num;
                string senha;

                cout << "\n  -- EXTRATO --\n";
                cout << "  Numero da conta : "; cin >> num; cin.ignore();
                cout << "  Senha           : "; getline(cin, senha);

                Conta* c = banco.autenticar(num, senha);
                if (c != nullptr) c->exibirExtrato();
                break;
            }

            case 6: {
                banco.listarContas();
                break;
            }

            case 7: {
                int    num;
                string senha;

                cout << "\n  -- ENCERRAR CONTA --\n";
                cout << "  Numero da conta : "; cin >> num; cin.ignore();
                cout << "  Senha           : "; getline(cin, senha);

                Conta* c = banco.autenticar(num, senha);
                if (c != nullptr) {
                    char confirma;
                    cout << "  Confirma encerramento? (s/n): "; cin >> confirma;
                    if (confirma == 's' || confirma == 'S') {
                        c->encerrar();
                        cout << "  Conta encerrada.\n";
                    } else {
                        cout << "  Operacao cancelada.\n";
                    }
                }
                break;
            }

            case 8: {
                banco.relatorio();
                break;
            }

            case 0: {
                rodando = false;
                break;
            }

            default:
                cout << "  Opcao invalida!\n";
        }

    } while (rodando);

    cout << "\n  Encerrando o sistema. Ate logo!\n";
    return 0;
}
