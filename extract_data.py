import serial
import csv

port_serie = 'COM11' # Changez si besoin
baudrate = 115200

try:
    ser = serial.Serial(port_serie, baudrate)
    print("Enregistrement... (Ctrl+C pour arrêter)")
    
    with open("donnees_propres.csv", mode='w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(["Temps_ms", "Valeur"])
        
        while True:
            ligne = ser.readline().decode('utf-8').strip()
            if "," in ligne:
                # On coupe la ligne en deux : le temps et la valeur
                temps, valeur = ligne.split(",")
                writer.writerow([temps, valeur])

except KeyboardInterrupt:
    print("Fini !")
    ser.close()