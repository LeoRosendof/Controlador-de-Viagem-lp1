#include <iostream>
#include <vector>
#include <string>
#include "ControladorDeTransito.hpp"

int main() {
    ControladorDeTransito sistema;

    std::cout << "====================================================\n";
    std::cout << "      CARREGANDO BANCO DE DADOS (ARQUIVOS .TXT)     \n";
    std::cout << "====================================================\n\n";

    sistema.carregarCidades("cidades.txt");
    sistema.carregarTrajetos("trajetos.txt");
    sistema.carregarTransportes("transportes.txt");
    sistema.carregarPassageiros("passageiros.txt");

    std::cout << "\n====================================================\n";
    std::cout << "              INICIANDO SIMULACAO                   \n";
    std::cout << "====================================================\n\n";

    std::vector<std::string> listaPassageiros = {"Leonardo", "Lucas"};
    
    sistema.iniciarViagem("Viacao Nordeste", listaPassageiros, "Natal", "Fortaleza");

    // Avançando o tempo
    sistema.avancarHoras(2);
    
    // Relatório Final
    sistema.relatarEstado();

    return 0;
}