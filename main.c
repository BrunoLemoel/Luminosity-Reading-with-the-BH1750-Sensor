#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include <math.h>

// Configuração do BH1750
#define I2C_PORT i2c0
#define SDA_PIN 0
#define SCL_PIN 1
#define I2C_FREQ 400000  // 400kHz

// Endereços I2C do BH1750
#define BH1750_ADDR_LOW  0x23  // ADDR pin = LOW ou flutuando
#define BH1750_ADDR_HIGH 0x5C  // ADDR pin = HIGH

// Comandos BH1750
#define BH1750_POWER_DOWN    0x00
#define BH1750_POWER_ON      0x01
#define BH1750_RESET         0x07
#define BH1750_CONT_H_MODE   0x10  // Continuous H-Resolution Mode (1 lx resolução)
#define BH1750_CONT_H_MODE2  0x11  // Continuous H-Resolution Mode2 (0.5 lx resolução)
#define BH1750_CONT_L_MODE   0x13  // Continuous L-Resolution Mode (4 lx resolução)
#define BH1750_ONE_H_MODE    0x20  // One Time H-Resolution Mode
#define BH1750_ONE_H_MODE2   0x21  // One Time H-Resolution Mode2
#define BH1750_ONE_L_MODE    0x23  // One Time L-Resolution Mode

// Variáveis globais
static uint8_t bh1750_addr = BH1750_ADDR_LOW;  // Endereço padrão
static bool sensor_found = false;

// Função para inicializar o I2C
bool init_i2c() {
    printf("Inicializando I2C0...\n");
    printf("  - SDA: GPIO %d\n", SDA_PIN);
    printf("  - SCL: GPIO %d\n", SCL_PIN);
    printf("  - Frequência: %d Hz\n", I2C_FREQ);
    
    // Inicializar I2C
    i2c_init(I2C_PORT, I2C_FREQ);
    
    // Configurar pinos
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);
    
    printf("I2C inicializado com sucesso!\n");
    return true;
}

// Função para detectar o BH1750
bool detect_bh1750() {
    printf("\n--- DETECÇÃO DO SENSOR BH1750 ---\n");
    
    // Testar endereço LOW primeiro (mais comum)
    printf("Testando endereço 0x%02X (ADDR pin LOW/Float)...\n", BH1750_ADDR_LOW);
    uint8_t rxdata;
    int ret = i2c_read_blocking(I2C_PORT, BH1750_ADDR_LOW, &rxdata, 1, false);
    
    if (ret >= 0) {
        bh1750_addr = BH1750_ADDR_LOW;
        printf("✅ BH1750 encontrado no endereço 0x%02X\n", BH1750_ADDR_LOW);
        return true;
    }
    
    // Testar endereço HIGH
    printf("Testando endereço 0x%02X (ADDR pin HIGH)...\n", BH1750_ADDR_HIGH);
    ret = i2c_read_blocking(I2C_PORT, BH1750_ADDR_HIGH, &rxdata, 1, false);
    
    if (ret >= 0) {
        bh1750_addr = BH1750_ADDR_HIGH;
        printf("✅ BH1750 encontrado no endereço 0x%02X\n", BH1750_ADDR_HIGH);
        return true;
    }
    
    printf("❌ BH1750 não encontrado em nenhum endereço\n");
    printf("Verifique:\n");
    printf("  - Conexões físicas (SDA=GPIO%d, SCL=GPIO%d)\n", SDA_PIN, SCL_PIN);
    printf("  - Alimentação do sensor (3.3V)\n");
    printf("  - Resistores pull-up nas linhas I2C\n");
    
    return false;
}

// Função para inicializar o BH1750
bool init_bh1750() {
    printf("\n--- INICIALIZANDO BH1750 ---\n");
    
    // Comando POWER_ON
    uint8_t cmd = BH1750_POWER_ON;
    int ret = i2c_write_blocking(I2C_PORT, bh1750_addr, &cmd, 1, false);
    if (ret < 0) {
        printf("❌ Falha no comando POWER_ON\n");
        return false;
    }
    printf("✅ Sensor ligado (POWER_ON)\n");
    sleep_ms(10);
    
    // Comando RESET
    cmd = BH1750_RESET;
    ret = i2c_write_blocking(I2C_PORT, bh1750_addr, &cmd, 1, false);
    if (ret < 0) return false;
    sleep_ms(10);
    
    // Configurar modo contínuo de alta resolução
    cmd = BH1750_CONT_H_MODE;
    ret = i2c_write_blocking(I2C_PORT, bh1750_addr, &cmd, 1, false);
    if (ret < 0) return false;
    
    // Aguardar primeira medição
    printf("Aguardando primeira medição...\n");
    sleep_ms(180); // 120ms típico + margem
    
    return true;
}

// Função para ler luminosidade
float read_luminosity() {
    uint8_t data[2];
    int ret = i2c_read_blocking(I2C_PORT, bh1750_addr, data, 2, false);
    
    if (ret < 0) return -1.0f;
    
    // Combinar os dois bytes (MSB primeiro)
    uint16_t raw_value = (data[0] << 8) | data[1];
    
    // Converter para lux (fórmula padrão do BH1750)
    float lux = raw_value / 1.2f;
    
    return lux;
}

// Função para classificar o nível de luminosidade
const char* classify_light_level(float lux) {
    if (lux < 1) return "🌑 Escuridão Total";
    else if (lux < 10) return "🌒 Muito Escuro";
    else if (lux < 50) return "🌓 Escuro";
    else if (lux < 200) return "🌔 Ambiente Interno";
    else if (lux < 500) return "🌕 Bem Iluminado";
    else if (lux < 1000) return "☀️ Muito Claro";
    else if (lux < 10000) return "🌞 Luz do Dia";
    else return "🔆 Sol Direto";
}

int main() {
    stdio_init_all();
    
    printf("===============================================\n");
    printf("CONTROLE SENSOR BH1750 - LUMINOSIDADE\n");
    printf("Raspberry Pi Pico W\n");
    printf("===============================================\n");
    printf("Configuração:\n");
    printf("  - I2C: I2C0\n");
    printf("  - SDA: GPIO %d\n", SDA_PIN);
    printf("  - SCL: GPIO %d\n", SCL_PIN);
    printf("===============================================\n");
    
    // Inicializar I2C
    if (!init_i2c()) {
        printf("❌ Falha na inicialização do I2C\n");
        return -1;
    }
    
    sleep_ms(500);
    
    // Detectar sensor
    sensor_found = detect_bh1750();
    if (!sensor_found) {
        printf("\n❌ SENSOR NÃO ENCONTRADO!\n");
        printf("Verifique as conexões e reinicie o programa.\n");
        
        // Loop de espera por conexão
        while (true) {
            printf("\n⏳ Tentando detectar sensor novamente em 5s...\n");
            sleep_ms(5000);
            
            sensor_found = detect_bh1750();
            if (sensor_found) {
                printf("\n� SENSOR CONECTADO!\n");
                break;
            }
        }
    }
    
    // Inicializar sensor
    if (!init_bh1750()) {
        printf("❌ Falha na inicialização do sensor\n");
        return -1;
    }
    
    printf("\n🎯 SENSOR PRONTO! Iniciando leituras...\n");
    printf("===============================================\n");
    
    // Loop principal de leitura
    while (true) {
        float lux = read_luminosity();
        
        if (lux >= 0) {
            printf("%.1f lux\n", lux);
        } else {
            printf("Erro\n");
        }
        
        sleep_ms(1000);
    }
    
    return 0;
}
