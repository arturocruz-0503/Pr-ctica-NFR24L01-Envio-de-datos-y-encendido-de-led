Práctica NFR24L01 - Envío de datos y encendido de led
Integrantes: 

Luis Arturo Cruz Coria
Axel Johab Rodríguez Ortiz

Video demostrativo 
https://youtube.com/shorts/1nfzsFYazwE?feature=share 
Github
https://github.com/arturocruz-0503/Pr-ctica-NFR24L01-Envio-de-datos-y-encendido-de-led 

Objetivo del proyecto.

Mediante el uso de los módulos NRF24L01 establecer la comunicación entre dos microcontroladores, uno funcionando como receptor y otro como emisor para así encender un LED accionando un botón.

Descripción del proyecto.
El proyecto consiste en implementar un sistema de comunicación inalámbrica entre dos microcontroladores utilizando módulos NRF24L01, donde uno funcionará como emisor y el otro como receptor. La comunicación se realizará mediante radiofrecuencia en la banda de 2.4 GHz, permitiendo enviar y recibir datos de manera rápida y eficiente.

El microcontrolador configurado como emisor tendrá conectado un botón, el cual al ser presionado enviará una señal a través del módulo NRF24L01. Esta señal será recibida por el segundo microcontrolador configurado como receptor, el cual interpretará el mensaje recibido y encenderá un LED como respuesta a la acción realizada en el emisor.
Durante la ejecución del programa, en la terminal se mostrará información relacionada con el estado de la comunicación, como la activación del módulo NRF24L01 y la transmisión y recepción de datos entre los dispositivos. De esta forma, se podrá verificar que el mensaje enviado desde el emisor se recibe correctamente en el receptor.

Nota: El sistema utiliza el canal de comunicación por defecto del módulo NRF24L01, sin especificar uno manualmente mediante código.

Conexiones

Pin	GPIO ESP32	Descripción
VCC	VCC 3.3V	Alimentación 3.3V (IMPORTANTE NO CONECTAR A 5V)
GND	GND	Tierra
CE	4	Habilita la transmisión o recepción
CSN	5	Selección del dispositivo SPI
SCK	18	Reloj SPI
MOSI	23	Datos del microcontrolador al módulo
MISO	19	Datos del módulo al microcontrolador
IRQ	No conectado	Interrupción
Botón	14 del ESP32 transmisor	Botón para mandar señal
LED	2 del ESP32 receptor	LED que indica la recepción exitosa de la señal
Resistencia 330 Ohms	Un lado a GND y otro al ánodo del LED	Resistencia para el LED

Lógica de funcionamiento del programa

1. Configuración inicial

Al iniciar el programa se realiza la configuración del módulo NRF24L01, estableciendo los parámetros necesarios para la comunicación entre los dos microcontroladores.
Primero se inicia la comunicación serial para mostrar mensajes de estado en el monitor serial, lo que permite verificar el funcionamiento del sistema.

Posteriormente se configuran los pines utilizados por el sistema. En el transmisor se define el pin del botón como entrada con resistencia interna INPUT_PULLUP, mientras que en el receptor se configura el pin del LED como salida.

También se inicializa la comunicación SPI mediante la función SPI.begin(18,19,23,5), la cual permite que el microcontrolador se comunique con el módulo NRF24L01.

Después se inicializa el módulo de radio con radio.begin(). Si el módulo no es detectado, el programa muestra un mensaje de error en el monitor serial y detiene su ejecución. Si se detecta correctamente, se muestra un mensaje indicando que la antena está conectada.

Finalmente se configuran algunos parámetros de comunicación:

Canal de transmisión: 67

Nivel de potencia: RF24_PA_LOW

Velocidad de transmisión: 250 KBPS

Dirección del canal lógico (pipe): "00001"

2. Funcionamiento del transmisor (TX)

El dispositivo configurado como transmisor se coloca en modo de envío mediante la función radio.stopListening().

El programa se mantiene leyendo constantemente el estado del botón. Debido a que se utiliza INPUT_PULLUP, el botón estará en estado HIGH cuando no esté presionado y cambiará a LOW cuando sea presionado.

Cuando el usuario presiona el botón:

Se crea una variable llamada mensaje con valor 1.
Se muestra en el monitor serial el mensaje “Enviando señal…”.
El valor se envía al otro microcontrolador utilizando la función radio.write().
Después de intentar la transmisión, el sistema verifica si el envío fue exitoso:

Si la señal se envió correctamente, se muestra “Señal enviada correctamente”.

Si ocurre algún problema, se muestra “Error al enviar señal”.

Se agrega un pequeño delay de 500 ms para evitar múltiples envíos continuos al mantener presionado el botón.

3. Funcionamiento del receptor (RX)

El dispositivo configurado como receptor se coloca en modo de escucha utilizando la función radio.startListening().

El programa revisa continuamente si existe información disponible utilizando la función radio.available(). Cuando se detecta un mensaje entrante, el receptor procede a leerlo mediante radio.read().

Después de recibir la información:

Se muestra en el monitor serial el mensaje “Señal recibida”.

Se verifica el valor recibido.

Si el valor recibido es 1, el programa interpreta que el botón fue presionado en el transmisor, por lo que:

Se muestra en el monitor serial “Encendiendo LED”.

Se activa el LED conectado al pin 2.

El LED permanece encendido durante 1 segundo.

Finalmente el LED se apaga.

4. Verificación del funcionamiento

El funcionamiento del sistema puede comprobarse fácilmente observando el monitor serial y el comportamiento del LED.

Cada vez que se presione el botón en el transmisor, se enviará una señal inalámbrica mediante el módulo NRF24L01. El receptor detectará esta señal, mostrará el mensaje correspondiente en el monitor serial y encenderá el LED durante un segundo.

Si el botón no se presiona o el transmisor se encuentra apagado, el receptor permanecerá en espera sin recibir datos, lo que indica que no hay transmisión activa.

Para ejecutar:

1.- Instalar el software necesario

-Instalar el Arduino IDE en la computadora.
-Instalar el soporte para placas ESP32 en el Arduino IDE.
-Instalar la librería RF24:
-Ir a Herramientas → Administrar bibliotecas
	Buscar RF24
	Instalar la librería desarrollada por TMRh20.

2.- Realizar las conexiones del módulo NRF24L01 al ESP32

Conectar cada módulo NRF24L01 a su respectivo ESP32 siguiendo la tabla de conexiones anteriormente especificada.

3.- Configurar el código del transmisor

-Abrir Arduino IDE.
-Crear un nuevo sketch.
-Copiar el código del transmisor.
-Seleccionar la placa ESP32.
-Seleccionar el puerto COM correspondiente.
-Cargar el programa en el primer ESP32.

4.- Configurar el código del receptor

-Abrir otro sketch en Arduino IDE.
-Copiar el código del receptor.
-Seleccionar la placa ESP32.
-Seleccionar el puerto del segundo ESP32.
-Subir el programa al segundo ESP32.

5.- Abrir el monitor serial

-Abrir el Monitor Serial en ambos Arduino IDE.
-Configurar la velocidad en 115200 baudios.

Comprobar posibles errores

Si el sistema no funciona:

Verificar que el NRF24L01 esté alimentado con 3.3V.

Revisar que todos los cables estén bien conectados.

Confirmar que ambos códigos usen la misma dirección ("00001").

Verificar que ambos usen el mismo canal (15).

Revisar que la librería RF24 esté instalada correctamente.


