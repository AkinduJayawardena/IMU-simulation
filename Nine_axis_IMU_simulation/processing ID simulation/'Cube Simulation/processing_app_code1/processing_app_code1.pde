import processing.serial.*;

Serial myPort;

// Quaternion values
float w = 1, x = 0, y = 0, z = 0;

void setup() {
  size(600, 600, P3D);
  println(Serial.list());

  myPort = new Serial(this, "COM8", 115200);  // <- Manually set your port and baudrate
  myPort.bufferUntil('\n');

  textSize(16);
  textAlign(CENTER, CENTER);
}

void draw() {
  background(200);
  lights();
  translate(width / 2, height / 2, 0);

  // Normalize quaternion
  float mag = sqrt(w*w + x*x + y*y + z*z);
  if (mag > 0.0001) {
    w /= mag;
    x /= mag;
    y /= mag;
    z /= mag;
  }

  // Convert quaternion to rotation matrix
  float[][] R = quatToMatrix(w, -x, y, -z);

  // Apply rotation
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0,
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0,       0,       0,       1
  );

  // Draw cube
  drawColoredCube(150);

  // Draw corner axis
  pushMatrix();
  float half = 150 / 2.0;
  translate(-half, half, half);
  drawAxesWithLabels(60);
  popMatrix();

  // Draw text values of quaternion on screen top
  camera();  // reset view to 2D overlay
  fill(0);
  textAlign(LEFT);
  text("w: " + nf(w, 1, 4) + "   x: " + nf(x, 1, 4) +
       "   y: " + nf(y, 1, 4) + "   z: " + nf(z, 1, 4), 10, 20);
}

// ========== Helper functions below ==========

void drawColoredCube(float size) {
  float half = size / 2.0;
  stroke(0);
  strokeWeight(1);

  // Front (Z+)
  fill(0, 0, 255);
  beginShape(QUADS);
  vertex(-half, -half, half);
  vertex(half, -half, half);
  vertex(half, half, half);
  vertex(-half, half, half);
  endShape();

  // Back (Z-)
  fill(200);
  beginShape(QUADS);
  vertex(half, -half, -half);
  vertex(-half, -half, -half);
  vertex(-half, half, -half);
  vertex(half, half, -half);
  endShape();

  // Right (X+)
  fill(255, 0, 0);
  beginShape(QUADS);
  vertex(half, -half, half);
  vertex(half, -half, -half);
  vertex(half, half, -half);
  vertex(half, half, half);
  endShape();

  // Left (X-)
  fill(200);
  beginShape(QUADS);
  vertex(-half, -half, -half);
  vertex(-half, -half, half);
  vertex(-half, half, half);
  vertex(-half, half, -half);
  endShape();

  // Top (Y-)
  fill(0, 255, 0);
  beginShape(QUADS);
  vertex(-half, -half, -half);
  vertex(half, -half, -half);
  vertex(half, -half, half);
  vertex(-half, -half, half);
  endShape();

  // Bottom (Y+)
  fill(200);
  beginShape(QUADS);
  vertex(-half, half, half);
  vertex(half, half, half);
  vertex(half, half, -half);
  vertex(-half, half, -half);
  endShape();
}

void drawAxesWithLabels(float len) {
  strokeWeight(3);
  textSize(16);
  fill(255);

  // X (Red)
  stroke(255, 0, 0);
  line(0, 0, 0, len, 0, 0);
  pushMatrix();
  translate(len + 12, 0, 0);
  fill(255, 0, 0);
  text("X", 0, 0);
  popMatrix();

  // Y (Green)
  stroke(0, 255, 0);
  line(0, 0, 0, 0, -len, 0);
  pushMatrix();
  translate(0, -len - 12, 0);
  fill(0, 255, 0);
  text("Y", 0, 0);
  popMatrix();

  // Z (Blue)
  stroke(0, 0, 255);
  line(0, 0, 0, 0, 0, len);
  pushMatrix();
  translate(0, 0, len + 12);
  fill(0, 0, 255);
  text("Z", 0, 0);
  popMatrix();

  strokeWeight(1);
  fill(255);
}

float[][] quatToMatrix(float w, float x, float y, float z) {
  float[][] m = new float[3][3];
  m[0][0] = 1 - 2*(y*y + z*z);
  m[0][1] = 2*(x*y - z*w);
  m[0][2] = 2*(x*z + y*w);

  m[1][0] = 2*(x*y + z*w);
  m[1][1] = 1 - 2*(x*x + z*z);
  m[1][2] = 2*(y*z - x*w);
  
  m[2][0] = 2*(x*z - y*w);
  m[2][1] = 2*(y*z + x*w);
  m[2][2] = 1 - 2*(x*x + y*y);

  return m;
}

void serialEvent(Serial p) {
  String line = p.readStringUntil('\n');
  if (line != null) {
    line = line.trim();
    if (line.startsWith("Quaternion ->")) {
      try {
        String data = line.substring(line.indexOf("w:"));
        String[] parts = splitTokens(data, " :");
        if (parts.length >= 8) {
          w = float(parts[1]);
          x = float(parts[3]);
          y = float(parts[5]);
          z = float(parts[7]);
        }
      } catch (Exception e) {
        println("Parse error: " + e.getMessage());
      }
    }
  }
}
