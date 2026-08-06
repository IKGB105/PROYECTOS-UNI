import pygame
import math
import time

WIDTH, HEIGHT = 540, 960
FPS = 60

pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
clock = pygame.time.Clock()

# -------- 3D ROTATION --------

def rotate(point, ax, ay, az):
    x, y, z = point

    # Rotate X
    rad = math.radians(ax)
    y, z = y*math.cos(rad) - z*math.sin(rad), y*math.sin(rad) + z*math.cos(rad)

    # Rotate Y
    rad = math.radians(ay)
    x, z = z*math.sin(rad) + x*math.cos(rad), z*math.cos(rad) - x*math.sin(rad)

    # Rotate Z
    rad = math.radians(az)
    x, y = x*math.cos(rad) - y*math.sin(rad), x*math.sin(rad) + y*math.cos(rad)

    return (x, y, z)

def project(point):
    x, y, z = point
    d = 400
    factor = d / (d + z)
    return (x * factor + WIDTH//2, y * factor + HEIGHT//2)

# ----------- SHAPES -----------

def tetrahedron():
    s = 120
    return [
        (-s, -s, -s), (s, s, -s), (-s, s, s), (s, -s, s)
    ], [
        (0,1), (1,2), (2,3), (3,0), (0,2), (1,3)
    ]

def cube():
    s = 120
    pts = [(-s,-s,-s),(s,-s,-s),(s,s,-s),(-s,s,-s),
           (-s,-s,s),(s,-s,s),(s,s,s),(-s,s,s)]
    edges = [(0,1),(1,2),(2,3),(3,0),
             (4,5),(5,6),(6,7),(7,4),
             (0,4),(1,5),(2,6),(3,7)]
    return pts, edges

def octahedron():
    s = 150
    pts = [(0,0,-s),(s,0,0),(0,s,0),(-s,0,0),(0,-s,0),(0,0,s)]
    edges = [(0,1),(1,2),(2,3),(3,4),(4,1),
             (0,2),(0,3),(0,4),(5,1),(5,2),(5,3),(5,4)]
    return pts, edges

def icosahedron():
    t = (1 + math.sqrt(5)) / 2
    s = 90
    pts = []
    for x,y,z in [
        (-1,t,0),(1,t,0),(-1,-t,0),(1,-t,0),
        (0,-1,t),(0,1,t),(0,-1,-t),(0,1,-t),
        (t,0,-1),(t,0,1),(-t,0,-1),(-t,0,1)
    ]:
        pts.append((x*s, y*s, z*s))
    edges = []
    for i in range(len(pts)):
        for j in range(i+1,len(pts)):
            if sum((pts[i][k]-pts[j][k])**2 for k in range(3)) < (250**2):
                edges.append((i,j))
    return pts, edges

def dodecahedron():
    φ = (1 + math.sqrt(5)) / 2
    a, b = 100/φ, 100*φ
    pts = [
        (-a,-a,-a),(a,-a,-a),(a,a,-a),(-a,a,-a),
        (-a,-a,a),(a,-a,a),(a,a,a),(-a,a,a),
        (0,-b,-1/a),(0,b,-1/a),(0,-b,1/a),(0,b,1/a),
        (-b,-1/a,0),(b,-1/a,0),(b,1/a,0),(-b,1/a,0),
        (-1/a,0,-b),(1/a,0,-b),(1/a,0,b),(-1/a,0,b)
    ]
    edges = []
    for i in range(len(pts)):
        for j in range(i+1,len(pts)):
            if sum((pts[i][k]-pts[j][k])**2 for k in range(3)) < (200**2):
                edges.append((i,j))
    return pts, edges

def prism_n(n=30):
    pts=[]
    R=150
    H=150
    for i in range(n):
        ang = 2*math.pi*i/n
        pts.append((math.cos(ang)*R, math.sin(ang)*R, -H))
        pts.append((math.cos(ang)*R, math.sin(ang)*R,  H))
    edges=[]
    for i in range(0,2*n,2):
        edges.append((i,(i+2)%(2*n)))
        edges.append((i+1,(i+3)%(2*n)))
        edges.append((i,i+1))
    return pts,edges

# -------- SHAPE SEQUENCE --------

shapes = [
    tetrahedron,
    cube,
    octahedron,
    dodecahedron,
    icosahedron,
    lambda: prism_n(10),
    lambda: prism_n(20),
    lambda: prism_n(40)
]

current = 0
points, edges = shapes[current]()
change_time = time.time()

ax = ay = az = 0

# --------- MAIN LOOP ---------

running = True
while running:
    for e in pygame.event.get():
        if e.type == pygame.QUIT:
            running = False

    screen.fill((10,10,15))

    # Automatic shape switching
    if time.time() - change_time > 4:
        current = (current + 1) % len(shapes)
        points, edges = shapes[current]()
        change_time = time.time()

    ax += 1
    ay += 1
    az += 1

    # Rotate + project
    pts2d = [project(rotate(p, ax, ay, az)) for p in points]

    # Draw edges
    for a,b in edges:
        pygame.draw.line(screen, (255,255,255), pts2d[a], pts2d[b], 2)

    pygame.display.flip()
    clock.tick(FPS)

pygame.quit()
