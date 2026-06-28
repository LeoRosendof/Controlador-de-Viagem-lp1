#include <iostream>
#include "Cidade.hpp"
#include "Passageiro.hpp"
#include "Trajeto.hpp"

int main() {
    
    Cidade natal("Natal");
    Cidade recife("Recife");
    
    
    Passageiro fulano("Leonardo", &natal);

    
    Trajeto rota1(&natal, &recife, 'T', 290);

    
    std::cout << "Passageiro: " << fulano.getNome() << " esta em " << fulano.getLocalAtual()->getNome() << std::endl;
    
    std::cout << "Trajeto criado: De " << rota1.getOrigem()->getNome() 
              << " para " << rota1.getDestino()->getNome() << std::endl;
              
    std::cout << "Tipo: " << rota1.getTipo() << " | Distancia: " << rota1.getDistancia() << "km\n";

    return 0;
}