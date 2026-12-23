import pygame
import math
import cv2
import sys
import random
import threading
import tkinter as tk

# ---------------- SETTINGS ----------------
WIDTH, HEIGHT = 1920, 1080 
PIXEL = 4
FPS = 60
SUN_SIZE = 75
SUN_ROT_SPEED = 0.5
MAIN_RADIUS_MIN = 55
MAIN_RADIUS_MAX = 123
ORBIT_SPEED_MIN = 0.01
ORBIT_SPEED_MAX = 0.03
DRIFT_SPEED = 1.5
DRIFT_LIMIT = 500
SCALE = 99

ORIGINAL_MAIN_RADIUS_MIN = MAIN_RADIUS_MIN
ORIGINAL_MAIN_RADIUS_MAX = MAIN_RADIUS_MAX
ORIGINAL_DRIFT_LIMIT = DRIFT_LIMIT

# ---------------- PARTICLE CLASS ----------------
class Particle:
    def __init__(self, drift=False):
        self.drift = drift
        self.angle = random.uniform(0, 2*math.pi)
        self.orbit_speed = random.uniform(ORBIT_SPEED_MIN, ORBIT_SPEED_MAX)
        if self.drift:
            self.radius = random.uniform(MAIN_RADIUS_MIN, MAIN_RADIUS_MAX)
            self.drift_speed = DRIFT_SPEED
        else:
            self.radius = random.uniform(MAIN_RADIUS_MIN, MAIN_RADIUS_MAX)
            self.drift_speed = 0
        self.x = WIDTH//2 + self.radius * math.cos(self.angle)
        self.y = HEIGHT//2 + self.radius * math.sin(self.angle)

    def update(self):
        self.angle += self.orbit_speed
        if self.drift:
            self.radius += self.drift_speed
            if self.radius > DRIFT_LIMIT:
                self.radius = random.uniform(MAIN_RADIUS_MIN, MAIN_RADIUS_MAX)
                self.angle = random.uniform(0, 2*math.pi)
        self.x = WIDTH//2 + self.radius * math.cos(self.angle)
        self.y = HEIGHT//2 + self.radius * math.sin(self.angle)

    def draw(self, screen):
        dist = math.hypot(self.x - WIDTH//2, self.y - HEIGHT//2)
        t = min(dist / DRIFT_LIMIT, 1.0)
        if t < 0.33:
            local_t = t / 0.33
            r = 255
            g = int(50 + (165-50)*local_t)
            b = 0
        elif t < 0.66:
            local_t = (t-0.33)/0.33
            r = 255
            g = int(165 + (255-165)*local_t)
            b = 0
        else:
            local_t = (t-0.66)/0.34
            r = 255
            g = 255
            b = int(0 + 255*local_t)
        pygame.draw.rect(screen, (r,g,b),
                         (int(self.x//PIXEL)*PIXEL,int(self.y//PIXEL)*PIXEL, PIXEL, PIXEL))

# ---------------- PARTICLES ----------------
NUM_CORE = 800
NUM_DRIFT = 400
core_particles = [Particle(drift=False) for _ in range(NUM_CORE)]
drift_particles = [Particle(drift=True) for _ in range(NUM_DRIFT)]
particles = core_particles + drift_particles

# ---------------- SHARED VARIABLES ----------------
slider_values = {
    "core": NUM_CORE,
    "drift": NUM_DRIFT,
    "sun_size": SUN_SIZE,
    "orbit_speed": SUN_ROT_SPEED
}

# ---------------- TKINTER SLIDERS ----------------
def start_tk():
    root = tk.Tk()
    root.title("Controls")
    root.geometry("400x200")

    def update_core(val):
        slider_values["core"] = int(val)
    def update_drift(val):
        slider_values["drift"] = int(val)
    def update_sun_size(val):
        slider_values["sun_size"] = int(val)
    def update_orbit(val):
        slider_values["orbit_speed"] = float(val)

    tk.Label(root, text="Core Particles").pack()
    tk.Scale(root, from_=75, to=1700, orient="horizontal", command=update_core).pack(fill="x")
    tk.Label(root, text="Drift Particles").pack()
    tk.Scale(root, from_=100, to=8000, orient="horizontal", command=update_drift).pack(fill="x")
    tk.Label(root, text="Sun Size").pack()
    tk.Scale(root, from_=100, to=200, orient="horizontal", command=update_sun_size).pack(fill="x")
    tk.Label(root, text="Orbit Speed").pack()
    tk.Scale(root, from_=0, to=5, orient="horizontal", resolution=0.1, command=update_orbit).pack(fill="x")
    root.mainloop()

# Run Tkinter in separate thread
threading.Thread(target=start_tk, daemon=True).start()

# ---------------- PYGAME SETUP ----------------
pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
clock = pygame.time.Clock()

# Load sun frames
video_path = "sun.mp4"
cap = cv2.VideoCapture(video_path)
if not cap.isOpened():
    print("Error: Cannot open video file")
    sys.exit()

sun_frames = []
while True:
    ret, frame = cap.read()
    if not ret:
        break
    frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
    frame = pygame.surfarray.make_surface(frame.swapaxes(0,1))
    sun_frames.append(frame)
cap.release()

sun_frame_index = 0
SUN_POS = (WIDTH//2, HEIGHT//2)
sun_rotation_angle = 0

# ---------------- MAIN LOOP ----------------
running = True
while running:
    dt = clock.tick(FPS)/1000
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Update particle counts
    new_num_core = slider_values["core"]
    new_num_drift = slider_values["drift"]
    if new_num_core != len(core_particles):
        if new_num_core > len(core_particles):
            core_particles += [Particle(drift=False) for _ in range(new_num_core - len(core_particles))]
        else:
            core_particles = core_particles[:new_num_core]
    if new_num_drift != len(drift_particles):
        if new_num_drift > len(drift_particles):
            drift_particles += [Particle(drift=True) for _ in range(new_num_drift - len(drift_particles))]
        else:
            drift_particles = drift_particles[:new_num_drift]
    particles = core_particles + drift_particles

    # Update Sun and orbit bounds
    SUN_SIZE = slider_values["sun_size"]
    particle_speed = slider_values["orbit_speed"]
    scale_factor = SUN_SIZE / SCALE
    MAIN_RADIUS_MIN = ORIGINAL_MAIN_RADIUS_MIN * scale_factor
    MAIN_RADIUS_MAX = ORIGINAL_MAIN_RADIUS_MAX * scale_factor
    DRIFT_LIMIT = ORIGINAL_DRIFT_LIMIT * scale_factor

    # Update particles
    for p in particles:
        p.orbit_speed = (ORBIT_SPEED_MIN + (ORBIT_SPEED_MAX - ORBIT_SPEED_MIN) * random.random()) * particle_speed
        if p.drift and p.radius > DRIFT_LIMIT:
            p.radius = random.uniform(MAIN_RADIUS_MIN, MAIN_RADIUS_MAX)
            p.angle = random.uniform(0, 2*math.pi)
        p.update()

    # Draw main window
    screen.fill((0,0,0))
    sun_frame = pygame.transform.scale(sun_frames[sun_frame_index], (SUN_SIZE, SUN_SIZE))
    sun_frame = pygame.transform.rotate(sun_frame, sun_rotation_angle)
    rect = sun_frame.get_rect(center=SUN_POS)
    screen.blit(sun_frame, rect)
    sun_frame_index = (sun_frame_index + 1) % len(sun_frames)
    sun_rotation_angle = (sun_rotation_angle + 0.2) % 360

    for p in particles:
        p.draw(screen)
    pygame.display.update()
