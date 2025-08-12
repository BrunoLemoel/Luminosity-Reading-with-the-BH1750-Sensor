# Luminosity-Reading-with-the-BH1750-Sensor
Connected to the Pico W via I2C. It automatically detects the sensor, reads lux values, and classifies light intensity. Ideal for automation, environmental monitoring, and educational projects.  Features:  I2C Communication  Automatic Sensor Detection  Classification of Light Levels  Serial Output or Data Logging.


![20250731_214606](https://github.com/user-attachments/assets/ab2f1ca3-04bf-40c5-9cb3-9d1789b9229e)



## Aplicações

- Didática (ensino de sensores e microcontroladores)
- Automação residencial
- Monitoramento ambiental
- Qualquer contexto que exija medição precisa de luz ambiente

## Características do Projeto

- **Detecção automática** do endereço I2C do sensor (LOW: 0x23, HIGH: 0x5C)
- **Inicialização do sensor** e configuração para modo contínuo de alta resolução
- **Leitura periódica** dos valores de luminosidade (lux)
- **Classificação dos níveis de luz**: interpreta o valor lido e categoriza em faixas como “Escuridão Total”, “Ambiente Interno”, “Sol Direto”, etc.
- **Tratamento de erros**: detecta falhas de comunicação e orienta o usuário sobre possíveis causas e soluções, além de tentar reconectar automaticamente

## Estrutura Básica do Código

1. **Inclusão de Bibliotecas**  
   Utiliza bibliotecas padrão do C, Pico SDK e hardware I2C para suportar a comunicação e controle dos periféricos.

2. **Definição de Constantes**  
   Define pinos de SDA (GPIO 0) e SCL (GPIO 1), frequência do barramento (400kHz), comandos do BH1750 e seus endereços possíveis.

3. **Inicialização do Barramento I2C**  
   Função `init_i2c()`: configura o hardware, define pinos, habilita resistores pull-up e inicializa o periférico.

4. **Detecção e Inicialização do Sensor**  
   Função `detect_bh1750()`: tenta comunicar nos dois endereços possíveis; em caso de sucesso, registra o endereço.  
   Função `init_bh1750()`: envia comandos para ligar, resetar e configurar o sensor.

5. **Leitura da Luminosidade**  
   Função `read_luminosity()`: lê dados do sensor e converte para lux usando o fator de conversão padrão.

6. **Classificação do Nível de Luz**  
   Função `classify_light_level()`: interpreta e categoriza o valor de lux em diferentes faixas de intensidade luminosa.

7. **Loop Principal**  
   Após as inicializações, roda em loop contínuo lendo e imprimindo o valor de luminosidade a cada segundo. Se o sensor não for detectado, tenta reconectar continuamente.


<img width="1010" height="334" alt="Luminosidade" src="https://github.com/user-attachments/assets/5b9a4fa4-9eb7-427d-b95e-af0b455826be" />

   

## Tratamento de Erros e Resultados Esperados

- O sistema imprime em tempo real os valores de luminosidade em lux.
- Em caso de erro de comunicação, orienta o usuário a verificar conexões, alimentação e resistores pull-up.
- Tenta reconectar automaticamente caso o sensor não seja detectado.

### Possíveis Problemas

- Falta de resistores pull-up
- Conexões inadequadas
- Alimentação insuficiente
- Sensor danificado

## Conclusão

O projeto apresenta uma solução robusta e didática para medição de luminosidade usando o BH1750 no Raspberry Pi Pico W. Pode ser expandido para aplicações como sistemas de iluminação automática, integração com IoT ou controle ambiental. O código é modular, com documentação clara das etapas, justificativas técnicas e cuidados para garantir confiabilidade e escalabilidade.
