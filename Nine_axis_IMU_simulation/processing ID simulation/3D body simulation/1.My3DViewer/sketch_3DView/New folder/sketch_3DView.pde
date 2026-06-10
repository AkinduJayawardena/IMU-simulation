/*PShape model;
float angle = 0;

void setup() {
  size(800, 600, P3D);
  model = loadShape("scene.obj");  // Make sure the file name matches
}

void draw() {
  background(200);
  lights();  // Add basic lighting

  translate(width/2, height/2, 0); // Move model to center
  rotateY(angle);  // Rotate around Y-axis
  rotateX(-PI/6);  // Slight tilt for 3D view

  shape(model, 0, 0);
  angle += 0.01;  // Continuous rotation
}*/
PShape model;

float rotX = 0;
float rotY = 0;
float zoom = 1;

float lastX, lastY;
boolean isDragging = false;

void setup() {
  size(900, 700, P3D);
  model = loadShape("scene.obj");  // Replace with your file name
}

void draw() {
  background(220);
  lights();

  translate(width/2, height/2, 0);
  scale(zoom);
  rotateX(rotX);
  rotateY(rotY);

  shape(model, 0, 0);
}

// Mouse drag rotation
void mousePressed() {
  lastX = mouseX;
  lastY = mouseY;
  isDragging = true;
}

void mouseDragged() {
  if (isDragging) {
    rotY += (mouseX - lastX) * 0.01;
    rotX += (mouseY - lastY) * 0.01;
    lastX = mouseX;
    lastY = mouseY;
  }
}

void mouseReleased() {
  isDragging = false;
}

// Mouse wheel zoom
void mouseWheel(MouseEvent event) {
  float e = event.getCount();
  zoom -= e * 0.05;
  zoom = constrain(zoom, 0.2, 5);
}
