import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import tkinter as tk
import time

class MultiPlotter:
    def __init__(self, parent):
        self.parent = parent

        self.figure = plt.Figure(figsize=(10, 6))
        self.ax = self.figure.add_subplot(111)
        self.ax.set_title("Vitesses du vent - Capteurs")
        self.ax.set_xlabel("Temps (s)")
        self.ax.set_ylabel("Vitesse (m/s)")
        self.ax.set_ylim(0, 80)
        self.ax.set_xlim(left=0)
        self.ax.grid(True)

        self.canvas = FigureCanvasTkAgg(self.figure, master=self.parent)
        self.canvas_widget = self.canvas.get_tk_widget()
        self.canvas_widget.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

        self.canvas_widget.bind("<Control-MouseWheel>", self._on_ctrl_mousewheel)
        self.canvas_widget.bind("<ButtonPress-1>", self._on_press)
        self.canvas_widget.bind("<B1-Motion>", self._on_drag)

        self._drag_start = None

        self.data = {str(i): [] for i in range(1, 9)}  # Stocke (timestamp, valeur)
        self.lines = {}
        self.start_time = None

        self._init_lines()
        self.canvas.draw()

    def _init_lines(self):
        colors = plt.cm.get_cmap('tab10', 8)
        for i, ID in enumerate(self.data.keys()):
            line, = self.ax.plot([], [], label=f"ID {ID}", color=colors(i))
            self.lines[ID] = line
        self.ax.legend()

    def add_value(self, ID, value):
        if ID not in self.data:
            return

        if self.start_time is None:
            self.start_time = time.time()

        now = time.time() - self.start_time
        self.data[ID].append((now, value))
        self.update()

    def update(self):
        for ID, line in self.lines.items():
            data = self.data[ID]
            if data:
                x_vals = [t for t, _ in data]
                y_vals = [v for _, v in data]
                line.set_data(x_vals, y_vals)

        all_times = [t for data in self.data.values() for (t, _) in data if data]
        if all_times:
            max_time = max(all_times)
            self.ax.set_xlim(0, max_time + 1)
        else:
            self.ax.set_xlim(0, 1)

        self.ax.relim()
        self.ax.autoscale_view(tight=False)
        self.canvas.draw()

    def update_visible_lines(self, visible_ids):
        for ID, line in self.lines.items():
            line.set_visible(visible_ids[ID].get())
        self.canvas.draw()

    def reset(self):
        for ID in self.data:
            self.data[ID].clear()
        self.start_time = None
        self.update()

    def _on_ctrl_mousewheel(self, event):
        ax = self.ax
        x_min, x_max = ax.get_xlim()
        y_min, y_max = ax.get_ylim()
        factor = 0.9 if event.delta > 0 else 1.1

        # Zoom horizontal
        x_center = (x_min + x_max) / 2
        x_range = (x_max - x_min) * factor / 2
        ax.set_xlim(x_center - x_range, x_center + x_range)

        # Zoom vertical
        y_center = (y_min + y_max) / 2
        y_range = (y_max - y_min) * factor / 2
        ax.set_ylim(y_center - y_range, y_center + y_range)

        self.canvas.draw()

    def _on_press(self, event):
        if event.state & 0x0004:  # Ignore si Ctrl est pressé
            return
        self._drag_start = (event.x, event.y)
        self._xlim_start = self.ax.get_xlim()
        self._ylim_start = self.ax.get_ylim()

    def _on_drag(self, event):
        if self._drag_start is None:
            return

        dx = event.x - self._drag_start[0]
        dy = event.y - self._drag_start[1]

        width = self.canvas_widget.winfo_width()
        height = self.canvas_widget.winfo_height()

        dx_ratio = dx / width
        dy_ratio = dy / height

        x0, x1 = self._xlim_start
        y0, y1 = self._ylim_start

        x_range = x1 - x0
        y_range = y1 - y0

        new_xlim = (x0 - dx_ratio * x_range, x1 - dx_ratio * x_range)
        new_ylim = (y0 + dy_ratio * y_range, y1 + dy_ratio * y_range)

        self.ax.set_xlim(new_xlim)
        self.ax.set_ylim(new_ylim)
        self.canvas.draw()

    def set_ylim(self, y_min, y_max):
        self.ax.set_ylim(y_min, y_max)
        self.canvas.draw()
