import tkinter as tk
import os
import sys
from ui.loading import LoadingFrame
from ui.connected import ConnectedFrame
from ui.interface import InterfaceFrame
from serial_comm.reader import detect_stlink_port

def resource_path(relative_path):
    """Retourne le chemin absolu vers le fichier, compatible PyInstaller."""
    try:
        base_path = sys._MEIPASS  # répertoire temporaire PyInstaller
    except Exception:
        base_path = os.path.abspath(".")
    return os.path.join(base_path, relative_path)

class MainApp(tk.Tk):

    #Initialise la fenêtre principale, définit la taille de celle-ci et affiche la fenêtre de chargement
    def __init__(self):
        super().__init__()
        self.title("App Anémomètre")
        self.geometry("1000x600")
        self.minsize(800, 500)

        # Appliquer une icône personnalisée
        self.iconbitmap(resource_path("assets/app_icon.ico"))

        self.container = tk.Frame(self)
        self.container.pack(fill=tk.BOTH, expand=True)
        self.container.grid_rowconfigure(0, weight=1)
        self.container.grid_columnconfigure(0, weight=1)

        self.frames = {}
        self.init_frames()
        self.show_frame("Loading")

    #Initialise toutes les fenêtres (chargement, connecté et interface principale), les stocks dans un dictionnaire
    def init_frames(self):
        for F in (LoadingFrame, ConnectedFrame, InterfaceFrame):
            frame = F(self.container, self)
            self.frames[F.__name__.replace("Frame", "")] = frame
            frame.grid(row=0, column=0, sticky="nsew")

    #Démarre la séquence visuelle indiquant que le STlink (port USB de la Nucleo) est connecté
    def show_frame(self, name):
        frame = self.frames[name]
        frame.tkraise()

    #Lance interface principale
    def start_connected_sequence(self, port):
        self.frames["Connected"].start(port)

    # Lance interface principale
    def start_interface(self, port):
        self.frames["Interface"].start(port)
        self.show_frame("Interface")

if __name__ == "__main__":
    app = MainApp()
    app.mainloop()
