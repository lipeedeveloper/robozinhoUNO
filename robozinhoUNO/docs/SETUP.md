# Setup Rápido

1. Instale o PlatformIO no VS Code.
2. Abra a pasta `robozinhoUNO`.
3. Compile o Arduino Uno:

```powershell
cd c:\Users\Anatalia\Downloads\robozinhoUNO
pio run -e uno
```

4. Compile o ESP32:

```powershell
pio run -e esp32dev
```

5. Carregue o SPIFFS do ESP32:

```powershell
cd c:\Users\Anatalia\Downloads\robozinhoUNO
pio run -e esp32dev --target uploadfs
```

6. Grave os firmwares no Uno e ESP32.
7. Encontre o IP do ESP32 no monitor serial e acesse no navegador.
