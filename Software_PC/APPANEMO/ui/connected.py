import tkinter as tk
from PIL import Image, ImageTk
import threading
import time
import os
import sys

def resource_path(relative_path):
    """Retourne le chemin absolu, compatible PyInstaller."""
    try:
        base_path = sys._MEIPASS
    except AttributeError:
        base_path = os.path.abspath(".")
    return os.path.join(base_path, relative_path)

class ConnectedFrame(tk.Frame):
    def __init__(self, parent, controller):
        super().__init__(parent)
        self.controller = controller
        self.configure(bg="white")

        self.label = tk.Label(self, text="ST-Link connecté !", font=("Helvetica", 18), bg="white")
        self.label.pack(pady=20)

        try:
            img_path = resource_path("assets/speed.png")
            self.original_img = Image.open(img_path)
            self.tk_img = ImageTk.PhotoImage(self.original_img)
            self.image_label = tk.Label(self, image=self.tk_img, bg="white")
            self.image_label.pack(pady=10)
            self.mirror_state = False
            self.animate_image()
        except Exception as e:
            print("Erreur chargement image:", e)

    def animate_image(self):
        flipped = self.original_img.transpose(Image.FLIP_LEFT_RIGHT) if self.mirror_state else self.original_img
        self.tk_img = ImageTk.PhotoImage(flipped)
        self.image_label.configure(image=self.tk_img)
        self.mirror_state = not self.mirror_state
        self.after(200, self.animate_image)

    def start(self, port):
        threading.Thread(target=self._wait_then_continue, args=(port,), daemon=True).start()

    def _wait_then_continue(self, port):
        time.sleep(3)
        self.controller.start_interface(port)
