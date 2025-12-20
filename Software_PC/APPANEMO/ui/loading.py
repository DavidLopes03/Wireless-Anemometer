import tkinter as tk
from PIL import Image, ImageTk
import threading
import time
import os
import sys
from serial_comm.reader import detect_stlink_port

def resource_path(relative_path):
    """Obtenir le chemin absolu vers une ressource, compatible avec PyInstaller"""
    try:
        base_path = sys._MEIPASS  # utilisé par PyInstaller
    except Exception:
        base_path = os.path.abspath(".")
    return os.path.join(base_path, relative_path)

class LoadingFrame(tk.Frame):

    #Initialise l’interface graphique, les images et la détection du STlink
    def __init__(self, parent, controller):
        super().__init__(parent)
        self.controller = controller
        self.configure(bg="white")

        # Grid layout
        self.rowconfigure(0, weight=1)
        self.rowconfigure(1, weight=2)
        self.rowconfigure(2, weight=2)
        self.columnconfigure(0, weight=1)

        # Texte
        self.label = tk.Label(self, text="Connexion au ST-Link...", font=("Helvetica", 16), bg="white")
        self.label.grid(row=0, column=0, pady=10, sticky="n")

        # Images originales avec chemins relatifs sécurisés
        self.original_img = Image.open(resource_path("assets/loading.png"))
        self.base_img = Image.open(resource_path("assets/no-connection.png"))
        self.angle = 0

        # Labels pour images
        self.image_label = tk.Label(self, bg="white")
        self.image_label.grid(row=1, column=0)

        self.base_label = tk.Label(self, bg="white")
        self.base_label.grid(row=2, column=0)

        self.bind('<Configure>', self.on_resize)

        self.animate_rotation()
        threading.Thread(target=self.check_connection, daemon=True).start()

    #Adapte dynamiquement la taille des images et du texte en fonction de la taille de la fenêtre
    def on_resize(self, event=None):
        width = self.winfo_width()
        height = self.winfo_height()
        max_img_size = max(50, min(width, height) // 4)

        # Resize and rotate loading image
        resized = self.original_img.resize((max_img_size, max_img_size), Image.Resampling.LANCZOS)
        rotated = resized.rotate(self.angle)
        self.tk_img = ImageTk.PhotoImage(rotated)
        self.image_label.configure(image=self.tk_img)

        # Resize base image
        resized_base = self.base_img.resize((max_img_size, max_img_size), Image.Resampling.LANCZOS)
        self.tk_base_img = ImageTk.PhotoImage(resized_base)
        self.base_label.configure(image=self.tk_base_img)

        # Resize text
        font_size = max(12, int(height * 0.04))
        self.label.config(font=("Helvetica", font_size))

    #Crée une animation de rotation de l’image de chargement
    def animate_rotation(self):
        self.angle = (self.angle + 10) % 360
        self.on_resize()
        self.after(100, self.animate_rotation)

    #Détecte si le STlink est connecté, s’il est connecté bascule vers la fenêtre « connecté »
    def check_connection(self):
        while True:
            port = detect_stlink_port()
            if port:
                self.controller.after(100, lambda: self.controller.show_frame("Connected"))
                self.controller.after(200, lambda: self.controller.start_connected_sequence(port))
                break
            time.sleep(1)
