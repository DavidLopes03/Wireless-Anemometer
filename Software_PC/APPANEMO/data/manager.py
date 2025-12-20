import csv
import time

class DataManager:

    #Initialise la structure des données pour stocker la mesure des capteurs
    def __init__(self):
        self.data = {str(i): [] for i in range(1, 9)}  # Données par ID capteur
        self.start_time = None  # Timestamp de début de test

    #Ajoute la valeur associée à l’ID avec le temps
    def add(self, ID, value):
        if ID in self.data:
            if self.start_time is None:
                self.start_time = time.time()
            timestamp = time.time() - self.start_time  # Temps relatif
            self.data[ID].append((timestamp, value))


    def add_data(self, ID, value):
        self.add(ID, value)

    #Réinitialise la liste des mesures enregistrées
    def reset(self):
        self.data = {str(i): [] for i in range(1, 9)}
        self.start_time = None

    #Sauvegarde les données dans un fichier CSV
    def save_to_csv(self, filepath):
        with open(filepath, mode='w', newline='') as file:
            writer = csv.writer(file)
            writer.writerow(["ID", "Temps (s)", "Vitesse (m/s)"])
            for ID, values in self.data.items():
                for timestamp, value in values:
                    writer.writerow([ID, round(timestamp, 2), value])
