import serial
import serial.tools.list_ports
import threading

class SerialReader:

    #Gère l'ouverture d'un port série, la lecture des données en arrière-plan,
    #et appelle des fonctions de traitement ou de gestion de déconnexion
    def __init__(self, port, callback, on_disconnect=None):
        self.port = port
        self.callback = callback
        self.on_disconnect = on_disconnect
        self.serial = None
        self.thread = None
        self.running = False

    #Lance un test
    def start(self):
        try:
            self.serial = serial.Serial(self.port, 9600, timeout=1)
            self.running = True
            self.thread = threading.Thread(target=self.read_loop, daemon=True)
            self.thread.start()
        except Exception as e:
            print(f"Erreur ouverture port: {e}")
            if self.on_disconnect:
                self.on_disconnect()

    #Arrête un test
    def stop(self):
        self.running = False
        if self.serial and self.serial.is_open:
            try:
                self.serial.close()
            except:
                pass

    #Lit les données du port série et extrait la valeur et l’id, déclenche la fonction on_disconnect
    #en cas de déconnexion ou erreur
    def read_loop(self):
        while self.running:
            try:
                if not self.serial or not self.serial.is_open:
                    raise serial.SerialException("Port fermé")

                line = self.serial.readline().decode('utf-8').strip()
                if line:
                    parts = line.split()
                    if len(parts) == 2 and parts[0].isdigit():
                        ID, vitesse = parts
                        try:
                            value = float(vitesse)
                            self.callback(ID, value)
                        except ValueError:
                            pass

            except (serial.SerialException, OSError) as e:
                print(f"Déconnexion détectée : {e}")
                self.running = False
                self.stop()
                if self.on_disconnect:
                    self.on_disconnect()
                break

            except Exception as e:
                print(f"Erreur lecture: {e}")

#Détecte si le STlink est connecté (port USB de la Nucleo) identifié par le nom
def detect_stlink_port():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if 'STLink' in port.description or 'STMicroelectronics' in str(port.manufacturer):
            return port.device
    return None
