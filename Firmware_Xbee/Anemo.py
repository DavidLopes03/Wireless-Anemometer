import xbee
import machine
import time

# Adresse courte ZigBee du coordinateur (par défaut : 0x0000)
COORD_ADDR = 0x0000

# Initialisation des broches
pin = machine.Pin("D3", machine.Pin.IN)        # Lecture du signal de l’anémomètre (entrée)
led = machine.Pin("D1", machine.Pin.OUT)       # LED pour indiquer le succès de transmission
ESCLAVE_ID = 1                                 # Identifiant unique de ce capteur (1 octet)

# Paramètres de mesure
periode = 500       # Période d'échantillonnage en millisecondes (500 ms = 2 Hz)



# Boucle principale : mesure → traitement → envoi
while True:
    count = 0  # Réinitialisation du compteur de fronts montants
    start_time = time.ticks_ms()  # Point de départ du chronomètre
    previous_state = pin.value()  # État précédent du signal pour détecter les transitions

    # Mesure de la fréquence sur "periode" millisecondes
    while time.ticks_diff(time.ticks_ms(), start_time) < periode:
        current_state = pin.value()
        if current_state == 1 and previous_state == 0:
            count += 1  # Un front montant détecté
        previous_state = current_state

    # Calcul de la fréquence (en Hz) et de la vitesse (en m/s)


    freq = count * (1000 / periode)               # Conversion : Hz = (nb de fronts / période en sec)
    freqX100 = freq *100

    # Format de la trame : [ID (1 octet)] + [vitesse (4 octets)]
    payload = bytes([ESCLAVE_ID]) + freqX100.to_bytes(4, 'big')

    # Envoi de la trame ZigBee au coordinateur
    try:
        xbee.transmit(COORD_ADDR, payload)  # Transmission via ZigBee
        led.value(1)                        # LED allumée si envoi réussi
    except Exception as e:
        led.value(0)                        # LED éteinte en cas d’échec

    # Attente pour compléter la période exacte de mesure
    elapsed = time.ticks_diff(time.ticks_ms(), start_time)
    if elapsed < periode:
        time.sleep_ms(periode - elapsed)    # Maintien d’une fréquence de 2 Hz
