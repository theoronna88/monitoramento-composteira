# Monitoramento de Composteiras

Este projeto utiliza um ESP8266 para monitorar a temperatura e umidade de composteiras e enviar os dados para o Google Firebase (Firestore).

## Funcionalidades

- Leitura de temperatura de múltiplos sensores DS18B20.
- Leitura de umidade de 4 sensores analógicos (multiplexados).
- Sincronização de horário via NTP.
- Envio de dados para o Firebase Firestore a cada hora.

## Hardware Necessário

- Microcontrolador ESP8266 (ex: NodeMCU).
- Sensores de temperatura DS18B20 (até 4).
- Sensores de umidade de solo analógicos (4 unidades).
- Resistores e jumpers para conexões.
- Multiplexador (implementado via controle de pinos digitais para alimentação dos sensores, se aplicável ao circuito).

## Bibliotecas Utilizadas

Certifique-se de instalar as seguintes bibliotecas na Arduino IDE:

- `ESP8266WiFi`
- `OneWire`
- `DallasTemperature`
- `Firebase ESP Client`
- `NTPClient`

## Configuração

Antes de carregar o código, configure as seguintes definições no arquivo `composteira1.ino`:

1.  **Credenciais Wi-Fi**:

    ```cpp
    const char* ssid = "SEU_SSID";
    const char* password = "SUA_SENHA";
    ```

2.  **Firebase**:
    - `API_KEY`: Chave da API do seu projeto Firebase.
    - `FIREBASE_PROJECT_ID`: ID do projeto Firebase.
    - `USER_EMAIL`: Email de um usuário autenticado no Firebase Authentication.
    - `USER_PASSWORD`: Senha do usuário.

## Como Funciona

1.  **Setup**: O ESP8266 conecta-se ao Wi-Fi, inicializa o cliente NTP para obter a hora correta e conecta-se ao Firebase.
2.  **Loop**:
    - Obtém a hora atual.
    - Lê as temperaturas dos sensores DS18B20.
    - Lê a umidade dos 4 sensores analógicos sequencialmente (ativando um por vez).
    - Monta um objeto JSON com os dados.
    - Envia o documento para a coleção `monitoramento1` no Firestore.
    - Entra em modo de espera (delay) por 1 hora (3600000 ms).

## Estrutura do Documento no Firestore

O documento criado terá os seguintes campos:

- `fields/ENDERECO_SENSOR_TEMP/doubleValue`: Valor da temperatura.
- `fields/umidadeX/doubleValue`: Valor da umidade (1 a 4).
- `fields/data_hora/stringValue`: Data e hora formatada.
- `fields/timestamp/doubleValue`: Timestamp Unix.

## Licença

Este projeto está licenciado sob a licença MIT - veja o arquivo LICENSE para mais detalhes.

## Contato

Theo Ronna  
Email: theo@ronna.com.br
