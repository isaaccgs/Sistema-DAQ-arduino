import serial
import time

# Configuración del puerto de la placa arduino para que python entienda 
PUERTO = 'COM8' 
BAUDIOS = 9600

try:
    # Iniciar conexión serial, paso de seguridad
    print(f"Intentando conectar al puerto {PUERTO}...")
    arduino = serial.Serial(PUERTO, BAUDIOS)
    time.sleep(2) # Darle 2 segundos al Arduino para reiniciar tras conectar
    
    print("\nSISTEMA DAQ CONECTADO. Recibiendo datos...\n")
    print("-" * 50)

    while True:
        # Si hay datos esperando en el cable USB
        if arduino.in_waiting > 0:
            # Leer la línea y decodificarla a texto normal 
            linea = arduino.readline().decode('utf-8').rstrip()
            
            # string separado usando la coma como marca de corte
            datos = linea.split(',')

            # asegurar de que el paquete llegó completo con los 2 datos
            if len(datos) == 2:
                pot_raw = datos[0]
                temp_c = datos[1]
                
                # Mostrar los datos en pantalla ya procesados
                print(f"Perilla (Basura): {pot_raw:>4} | Temp. LM35: {temp_c:>5} °C")

except KeyboardInterrupt:
    print("\nLectura detenida por el usuario.")
except Exception as e:  
    print(f"\nError crítico: {e}")
finally:
    # Siempre cerrar el puerto al terminar
    if 'arduino' in locals() and arduino.is_open:
        arduino.close()
        print("Puerto serial cerrado. Línea liberada.")