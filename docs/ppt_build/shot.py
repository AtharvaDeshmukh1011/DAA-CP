import os, sys, random, ctypes
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "gui"))
try: ctypes.windll.shcore.SetProcessDpiAwareness(2)
except Exception: pass
from PIL import ImageGrab
import app as A
random.seed(4)
w = A.TSPApp(); w.attributes("-topmost", True); w.lift()
w.algo_menu.set("Greedy Edge"); w.city_slider.set(30); w._on_city_slider(30)
w._regenerate_random(30); w.instant_var.set(True)
w.after(800, w._start_run)
def grab():
    w.lift(); w.update(); import time; time.sleep(0.4)
    x,y=w.winfo_rootx(),w.winfo_rooty()
    ImageGrab.grab(bbox=(x,y,x+w.winfo_width(),y+w.winfo_height()),all_screens=True).save(sys.argv[1])
    w.destroy()
w.after(3500, grab)
w.mainloop()
