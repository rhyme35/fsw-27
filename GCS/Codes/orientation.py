import sys  # Add this import
import serial
import time
from OpenGL.GL import *
from OpenGL.GLUT import *
from OpenGL.GLU import *
import math

# Serial port configuration
serial_port = serial.Serial('COM9', 9600)  # Replace 'COM9' with your port
time.sleep(2)  # Allow serial port to fully initialize.

# Cylinder dimensions (in millimeters)
cylinder_diameter = 72.0  # Scaled down
cylinder_height = 185.0  # Scaled down
cylinder_radius = cylinder_diameter / 2.0

# Rotation angles
roll, pitch, yaw = 0.0, 0.0, 0.0

def draw_cylinder():
    quad = gluNewQuadric()
    glColor3f(1.0, 1.0, 0.0)  # Light blue color
    gluCylinder(quad, cylinder_radius, cylinder_radius, cylinder_height, 32, 32)
    gluDisk(quad, 0, cylinder_radius, 32, 1)  # Draw bottom disk
    glTranslatef(0.0, 0.0, cylinder_height)
    gluDisk(quad, 0, cylinder_radius, 32, 1)  # Draw top disk
    glTranslatef(0.0, 0.0, -cylinder_height)  # Reset translation
    error = glGetError()
    if error != GL_NO_ERROR:
        print(f"draw_cylinder OpenGL error: {gluErrorString(error)}")

def init_gl():
    glClearColor(0.0, 0.0, 0.0, 1.0)  # Set background color to black
    glEnable(GL_DEPTH_TEST)
    glEnable(GL_LIGHTING)
    glEnable(GL_LIGHT0)
    glLightfv(GL_LIGHT0, GL_POSITION, [0, 0, 1, 0])
    glLightfv(GL_LIGHT0, GL_DIFFUSE, [1, 1, 1, 1])
    glMatrixMode(GL_PROJECTION)
    gluPerspective(45, 1.0, 0.1, 1000.0)  # Restore original zoom level
    glMatrixMode(GL_MODELVIEW)

def draw():
    global roll, pitch, yaw
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)
    glLoadIdentity()
    gluLookAt(0, 800, 400, 0, 0, 0, 0, 0, 1)  # Change the camera position to a new angle
    glTranslatef(0.0, cylinder_radius, -cylinder_height / 2.0)  # Adjust rotation center
    glRotatef(roll, 1.0, 0.0, 0.0)
    glRotatef(pitch, 0.0, 1.0, 0.0)
    glRotatef(yaw, 0.0, 0.0, 1.0)
    glTranslatef(0.0, 0.0, cylinder_height / 2.0)  # Adjust rotation center back
    draw_cylinder()
    error = glGetError()
    if error != GL_NO_ERROR:
        print(f"draw OpenGL error: {gluErrorString(error)}")
    glutSwapBuffers()

def update(value):
    global roll, pitch, yaw
    if serial_port.is_open:
        try:
            line = serial_port.readline().decode('utf-8').strip()
            print(line)  # Uncomment for serial debugging
            roll, pitch, yaw = map(float, line.split(','))
            pitch = -pitch  # Invert pitch for correct visualization
            yaw = -yaw  # Invert yaw for correct visualization
        except (ValueError, serial.SerialException) as e:
            print(f"Serial communication error: {e}")
    glutPostRedisplay()
    glutTimerFunc(10, update, 0)

def main():
    glutInit(sys.argv)  # Initialize GLUT with arguments
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH)
    glutInitWindowSize(800, 600)
    glutCreateWindow(b"MPU9250 Cylinder Visualization")  # Encode window title as bytes
    init_gl()  # Initialize OpenGL settings
    glutDisplayFunc(draw)
    glutTimerFunc(10, update, 0)
    glutMainLoop()

if __name__ == "__main__":
    main()