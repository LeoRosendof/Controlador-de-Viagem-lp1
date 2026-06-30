#include <iostream>
#include <string>
#include <vector>
#include "ControladorDeTransito.hpp"

int main() {
    ControladorDeTransito sistema;
    
    std::cout << "Carregando banco de dados...\n";
    sistema.carregarCidades("cidades.txt");
    sistema.carregarTrajetos("trajetos.txt");
    sistema.carregarTransportes("transportes.txt");
    sistema.carregarPassageiros("passageiros.txt");
    std::cout << "Dados carregados com sucesso!\n";

    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n======================================\n";
        std::cout << "       CONTROLADOR DE VIAGENS         \n";
        std::cout << "======================================\n";
        std::cout << "[1] Relatar Estado do Sistema\n";
        std::cout << "[2] Iniciar Nova Viagem\n";
        std::cout << "[3] Avancar o Tempo\n";
        std::cout << "[0] Sair\n";
        std::cout << "Escolha uma opcao: ";
        
        std::cin >> opcao;
        
        if (opcao == 1) {
            sistema.relatarEstado();
        }
        else if (opcao == 2) {
            std::string origem, destino, transporte, passageiro;
            
            std::cout << "Digite a Origem: ";
            std::cin >> origem;
            
            std::cout << "Digite o Destino: ";
            std::cin >> destino;
            
            std::cin.ignore();
            
            std::cout << "Nome do Transporte (ex: Viacao Nordeste): ";
            std::getline(std::cin, transporte);
            
            std::cout << "Nome do Passageiro: ";
            std::cin >> passageiro;
            
            std::vector<std::string> passageiros = {passageiro};
            sistema.iniciarViagem(transporte, passageiros, origem, destino);
        }
        else if (opcao == 3) {
            int horas;
            std::cout << "Quantas horas deseja avancar? ";
            std::cin >> horas;
            sistema.avancarHoras(horas);
        }
        else if (opcao != 0) {
            std::cout << "Opcao invalida. Tente novamente.\n";
        }
    }
    
    std::cout << "\nEncerrando o sistema. Ate logo!\n";
    return 0;
}