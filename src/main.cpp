#include <iostream>
#include "Cidade.hpp"
#include "Passageiro.hpp"
#include "Trajeto.hpp"
#include "Transporte.hpp"

int main() {
    // 1. Criando as Cidades
    Cidade natal("Natal");
    Cidade mossoro("Mossoro");

    // 2. Criando Passageiros
    Passageiro p1("Leonardo", &natal);
    Passageiro p2("Lucas", &natal);
    Passageiro p3("Ana", &natal);

    // 3. Criando um Trajeto Terrestre
    Trajeto rota(&natal, &mossoro, 'T', 280);

    // 4. Criando um ônibus com capacidade máxima de 2 passageiros
    // Parâmetros: nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, localAtual
    Transporte onibus("Onibus Expresso", 'T', 2, 80, 150, 1, &natal);

    std::cout << "====================================================\n";
    std::cout << "     TESTE INTEGRADOR: CONTROLADOR DE VIAGENS       \n";
    std::cout << "====================================================\n\n";

    std::cout << "Transporte criado: " << onibus.getNome() 
              << " | Tipo: " << onibus.getTipo() 
              << " | Capacidade Maxima: " << onibus.getCapacidade() << "\n";
    std::cout << "Localizacao inicial do transporte: " << onibus.getLocalAtual()->getNome() << "\n\n";

    std::cout << "Trajeto cadastrado: De " << rota.getOrigem()->getNome() 
              << " para " << rota.getDestino()->getNome() 
              << " (" << rota.getDistancia() << "km)\n\n";

    // 5. Testando o Embarque
    std::cout << "--- Iniciando Embarque ---\n";
    
    if (onibus.adicionarPassageiro(&p1)) {
        std::cout << "[OK] " << p1.getNome() << " entrou no transporte.\n";
    }
    if (onibus.adicionarPassageiro(&p2)) {
        std::cout << "[OK] " << p2.getNome() << " entrou no transporte.\n";
    }
    
    // Este terceiro embarque DEVE exibir a mensagem de aviso no Transporte.cpp
    if (onibus.adicionarPassageiro(&p3)) {
        std::cout << "[OK] " << p3.getNome() << " entrou no transporte.\n";
    }

    std::cout << "\nQuantidade total de passageiros a bordo: " << onibus.getQuantidadePassageiros() << "\n\n";

    // 6. Listando os passageiros que conseguiram embarcar
    onibus.listarPassageiros();

    std::cout << "\n====================================================\n";

    return 0;
}