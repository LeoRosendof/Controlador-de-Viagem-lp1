#include <iostream>
#include <vector>
#include <string>
#include "ControladorDeTransito.hpp"

int main() {
    // Gerenciador central
    ControladorDeTransito sistema;

    std::cout << "=== SISTEMA CONTROLADOR DE VIAGENS ===\n\n";

    // 1. Cadastrando Cidades
    sistema.cadastrarCidade("Natal");
    sistema.cadastrarCidade("Mossoro");

    // 2. Cadastrando Trajetos
    sistema.cadastrarTrajeto("Natal", "Mossoro", 'T', 280);

    // 3. Cadastrando Transportes
    sistema.cadastrarTransporte("Viacao Nordeste", 'T', 40, 80, 200, 1, "Natal");

    // 4. Cadastrando Passageiros
    sistema.cadastrarPassageiro("Leonardo", "Natal");
    sistema.cadastrarPassageiro("Lucas", "Natal");

    // 5. Relatório Inicial
    sistema.relatarEstado();

    // 6. Solicitando uma nova viagem
    std::cout << "\n--- SOLICITANDO NOVA VIAGEM ---\n";
    std::vector<std::string> listaPassageiros = {"Leonardo", "Lucas"};
    sistema.iniciarViagem("Viacao Nordeste", listaPassageiros, "Natal", "Mossoro");

    // 7. Avançando o tempo
    sistema.avancarHoras(2);
    
    // 8. Relatório Final
    sistema.relatarEstado();

    std::cout << "=== FIM DO TESTE ===\n";

    return 0;
}