import tkinter as tk
from tkinter import ttk, filedialog
import csv
import time

from utils.plotter import MultiPlotter
from data.manager import DataManager
from serial_comm.reader import SerialReader


class InterfaceFrame(tk.Frame):

    #Initialise tous les éléments de l’interface principale
    def __init__(self, parent, controller):
        super().__init__(parent)
        self.controller = controller
        self.pack_propagate(False)

        self.plotter = MultiPlotter(self)
        self.data_manager = DataManager()
        self.reader = None
        self.reader_running = False

        self.columnconfigure(0, weight=1)
        self.columnconfigure(1, weight=0)
        self.rowconfigure(0, weight=1)

        self.plotter.canvas_widget.grid(row=0, column=0, sticky="nsew")

        control_frame = tk.Frame(self)
        control_frame.grid(row=0, column=1, sticky="ns", padx=10, pady=10)

        self.visible_ids = {}
        for i in range(1, 9):
            var = tk.BooleanVar(value=True)
            cb = tk.Checkbutton(control_frame, text=f"Capteur {i}", variable=var,
                                command=self.update_visibility)
            cb.pack(anchor='w')
            self.visible_ids[str(i)] = var

        self.start_button = tk.Button(control_frame, text="Démarrer", command=self.start_reader)
        self.start_button.pack(pady=5)

        self.stop_button = tk.Button(control_frame, text="Arrêter", command=self.stop_reader, state=tk.DISABLED)
        self.stop_button.pack(pady=5)

        save_button = tk.Button(control_frame, text="Enregistrer CSV", command=self.save_data)
        save_button.pack(pady=10)

        reset_button = tk.Button(control_frame, text="Reset", command=self.reset)
        reset_button.pack(pady=5)

        tk.Label(control_frame, text="Y Min:").pack()
        self.y_min_entry = tk.Entry(control_frame)
        self.y_min_entry.insert(0, "0")
        self.y_min_entry.pack()

        tk.Label(control_frame, text="Y Max:").pack()
        self.y_max_entry = tk.Entry(control_frame)
        self.y_max_entry.insert(0, "80")
        self.y_max_entry.pack()

        apply_button = tk.Button(control_frame, text="Appliquer Y Lim", command=self.apply_ylim)
        apply_button.pack(pady=5)

    #Initialise la liaison avec le port série spécifié et surveille la connexion
    def start(self, port):
        self.reader = SerialReader(port, self.handle_data, on_disconnect=self.handle_disconnect)
        self.after(1000, self.monitor_connection)

    #Vérifie si la connexion série est active, sinon retourne à la fenêtre de connexion
    def monitor_connection(self):
        if not self.reader or not self.reader.serial:
            return

        try:
            if not self.reader.serial.is_open:
                raise Exception("Déconnecté")

            # Juste une vérification de l’état
            self.reader.serial.in_waiting

        except Exception as e:
            print(f"[MONITOR] Déconnexion détectée : {e}")
            self.handle_disconnect()
            return

        self.after(1000, self.monitor_connection)

    #Ajoute la donnée au graphique et la stocke dans la ram
    def handle_data(self, ID, value):
        self.plotter.add_value(ID, value)
        self.data_manager.add_data(ID, value)

    #Affiche les données des capteurs sur le graphique selon ceux sélectionnés
    def update_visibility(self):
        self.plotter.update_visible_lines(self.visible_ids)

    #Ouvre une fenêtre de dialogue pour enregistrer les données
    def save_data(self):
        file_path = filedialog.asksaveasfilename(defaultextension=".csv", filetypes=[("CSV files", "*.csv")])
        if file_path:
            self.data_manager.save_to_csv(file_path)

    #Réinitialise le graphique et les données dans la ram
    def reset(self):
        self.plotter.reset()
        self.data_manager.reset()

    #Applique les nouvelles limites de l’axe y (l’échelle de la vitesse en m/s)
    def apply_ylim(self):
        try:
            y_min = float(self.y_min_entry.get())
            y_max = float(self.y_max_entry.get())
            self.plotter.set_ylim(y_min, y_max)
        except ValueError:
            pass

    #Gère la déconnexion, désactive les boutons et retourne à la fenêtre de connexion
    def handle_disconnect(self):
        self.reader_running = False
        self.start_button.config(state=tk.NORMAL)
        self.stop_button.config(state=tk.DISABLED)
        self.controller.show_frame("Loading")

    #Lance la lecture des données
    def start_reader(self):
        if self.reader and not self.reader_running:
            self.reader.start()
            self.reader_running = True
            self.start_button.config(state=tk.DISABLED)
            self.stop_button.config(state=tk.NORMAL)

    #Arrête la lecture des données en cours
    def stop_reader(self):
        if self.reader and self.reader_running:
            self.reader.stop()
            self.reader_running = False
            self.start_button.config(state=tk.NORMAL)
            self.stop_button.config(state=tk.DISABLED)
