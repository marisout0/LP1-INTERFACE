
#include <iostream>
#include <vector>

class IControlavel {
public:
    virtual ~IControlavel() = default;
    virtual void ligar() = 0;
    virtual void desligar() = 0;
};

class IRelatavel {
public:
    virtual ~IRelatavel() = default;
    virtual void gerarRelatorio() = 0;
};

class IAtualizavel {
public:
    virtual ~IAtualizavel() = default;
    virtual void atualizarFirmware() = 0;
};

class Alexia : public IControlavel, public IRelatavel {
private:
    bool ligada = false;
public:
    void ligar() override {
        ligada = true;
        std::cout << "[Alexia] Ligada e ouvindo.\n";
    }
    
    void desligar() override {
        ligada = false;
        std::cout << "[Alexia] Desligada.\n";
    }
    
    void gerarRelatorio() override {
        if (ligada) {
            std::cout << "[Relatorio] Alexia processou 15 comandos de voz hoje.\n";
        } else {
            std::cout << "[Erro] Alexia precisa estar ligada para acessar o historico de comandos.\n";
        }
    }
};

class Geladeira : public IControlavel {
private:
    bool ligada = false;
    int temperatura = 12;

    void resfriar() {
        std::cout << "[Geladeira] Ajustando temperatura interna...\n";
        while (temperatura > 2) {
            std::cout << "   Temperatura atual: " << temperatura << " graus. Resfriando...\n";
            temperatura--; 
        }
        std::cout << "[Geladeira] Temperatura ideal de 2 graus atingida.\n";
    }

public:
    void ligar() override {
        ligada = true;
        std::cout << "[Geladeira] Compressor ligado.\n";
        resfriar();
    }
    
    void desligar() override {
        ligada = false;
        std::cout << "[Geladeira] Compressor desligado.\n";
    }
};

class LavaLouca : public IControlavel, public IAtualizavel {
private:
    bool lavando = false;
public:
    void ligar() override {
        lavando = true;
        std::cout << "[Lava-Louca] Ciclo de lavagem iniciado.\n";
    }
    
    void desligar() override {
        lavando = false;
        std::cout << "[Lava-Louca] Ciclo de lavagem interrompido.\n";
    }
    
    void atualizarFirmware() override {
        if (!lavando) {
            std::cout << "[Atualizacao] Firmware da Lava-louca atualizado com sucesso.\n";
        } else {
            std::cout << "[Erro] Nao e possivel atualizar enquanto a louca esta sendo lavada!\n";
        }
    }
};

class Smartwatch : public IControlavel, public IRelatavel, public IAtualizavel {
private:
    bool ligado = false;
    int nivelBateria = 100;
public:
    void ligar() override {
        ligado = true;
        std::cout << "[Smartwatch] Tela ativada.\n";
    }
    
    void desligar() override {
        ligado = false;
        std::cout << "[Smartwatch] Tela desativada.\n";
    }
    
    void gerarRelatorio() override {
        if (ligado) {
            std::cout << "[Relatorio] Voce deu 8500 passos hoje e queimou 400 calorias.\n";
        } else {
            std::cout << "[Erro] Ligue o smartwatch para ver os dados de saude.\n";
        }
    }

    void atualizarFirmware() override {
        if (nivelBateria > 50) {
            std::cout << "[Atualizacao] WatchOS atualizado para a ultima versao.\n";
        } else {
            std::cout << "[Erro] Bateria insuficiente para atualizar o Smartwatch.\n";
        }
    }
};

class FechaduraInteligente : public IControlavel, public IAtualizavel {
private:
    bool travada = true; 
public:
    void ligar() override {
        travada = true;
        std::cout << "[Fechadura] Sistema ativado: Porta Travada.\n";
    }
    
    void desligar() override {
        travada = false;
        std::cout << "[Fechadura] Sistema desativado: Porta Destravada.\n";
    }
    
    void atualizarFirmware() override {
        if (!travada) {
            std::cout << "[Atualizacao] Baixando firmware da Fechadura... 100% Atualizado.\n";
        } else {
            std::cout << "[Erro] Destrave a fechadura primeiro para atualizar!\n";
        }
    }
};

int main() {
    std::vector<IControlavel*> dispositivos;
    
    dispositivos.push_back(new Alexia());
    dispositivos.push_back(new Geladeira());
    dispositivos.push_back(new LavaLouca());
    dispositivos.push_back(new Smartwatch());
    dispositivos.push_back(new FechaduraInteligente());

    std::cout << "--- ACOES VIA INTERFACE ICONTROLAVEL ---\n\n";
    for (IControlavel* disp : dispositivos) {
        disp->ligar();
        std::cout << "-----------------------------------\n";
    }

    std::cout << "\n--- ACOES TRATADAS DINAMICAMENTE (Outras Interfaces) ---\n\n";
    for (IControlavel* disp : dispositivos) {
        
        IRelatavel* rel = dynamic_cast<IRelatavel*>(disp);
        if (rel) {
            rel->gerarRelatorio();
        }

        IAtualizavel* atu = dynamic_cast<IAtualizavel*>(disp);
        if (atu) {
            disp->desligar(); 
            atu->atualizarFirmware();
        }
    }

    for (IControlavel* disp : dispositivos) {
        delete disp;
    }
    dispositivos.clear();

    return 0;
}
