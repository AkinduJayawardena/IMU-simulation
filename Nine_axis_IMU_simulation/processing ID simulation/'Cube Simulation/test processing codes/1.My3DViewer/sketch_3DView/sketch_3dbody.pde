
/* code is working 100%
import processing.serial.*;
import processing.opengl.*;
import processing.core.*;

// Serial
Serial myPort;

// Quaternion values
float w = 1, x = 0, y = 0, z = 0;

// 3D model
PShape body;

void setup() {
  surface.setLocation(200, 100);

  size(800, 800, P3D);
  println(Serial.list());
  myPort = new Serial(this, "COM8", 115200);  // change COM port if needed
  myPort.bufferUntil('\n');

  // Load your model (must be in the sketch folder)
  body = loadShape("scene.obj");  // <-- change this to your actual filename
  body.scale(3.5);                 // adjust scale as needed
  body.translate(0, 0, 0);

  lights();
  textSize(16);
  textAlign(LEFT);
}

void draw() {
  background(200);
  lights();
  translate(width / 2, height / 2 +350, 0);

  // Normalize quaternion
  float mag = sqrt(w*w + x*x + y*y + z*z);
  if (mag > 0.0001) {
    w /= mag;
    x /= mag;
    y /= mag;
    z /= mag;
  }

  // Convert quaternion to rotation matrix
  float[][] R = quatToMatrix(w, x, y, z);

  // Apply rotation
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0,
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0,       0,       0,       1
  );

  // Draw your 3D model
  shape(body);

  // Show quaternion text
  camera();
  fill(0);
  text("w: " + nf(w,1,4) + "  x: " + nf(x,1,4) + "  y: " + nf(y,1,4) + "  z: " + nf(z,1,4), 10, 20);
}

// Convert quaternion to 3×3 rotation matrix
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
}*/

/*import processing.serial.*;
import processing.opengl.*;
import processing.core.*;

// Serial
Serial myPort;

// Quaternion values
float w = 1, x = 0, y = 0, z = 0;

// 3D model
PShape body;

void setup() {
  size(1000, 1000, P3D);
  surface.setLocation(200, 100);   // position of the window
  println(Serial.list());
  myPort = new Serial(this, "COM8", 115200);  // change COM port if needed
  myPort.bufferUntil('\n');

  // Load your model (must be in the sketch folder)
  body = loadShape("scene.obj");  // <-- change this to your actual filename
  body.scale(4);                  // adjust scale as needed
  body.translate(0, 0, 0);

  lights();
  textSize(16);
  textAlign(LEFT);
}

void draw() {
  background(200);
  lights();
  
  translate(width / 2, height / 2 + 300, 0);  // Move model slightly down
  
  // Draw reference axes (before rotation)
  pushMatrix();
  drawAxes(200);  // axis length = 200
  popMatrix();

  // Normalize quaternion
  float mag = sqrt(w*w + x*x + y*y + z*z);
  if (mag > 0.0001) {
    w /= mag;
    x /= mag;
    y /= mag;
    z /= mag;
  }

  // Convert quaternion to rotation matrix
  //float[][] R = quatToMatrix(w,-x, z, y);  // x  adjest to negative for match sensor and processing software and swap z <--> y
   
  float[][] R = quatToMatrix(w, x, y, z);  // x z adjest to negative for match sensor and processing software// 
  // Apply rotation
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0, 
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0,       0,       0,       1
  );

  // Draw your 3D model
  shape(body);

  // Show quaternion values
  camera();
  fill(0);
  text("w: " + nf(w,1,4) + "  x: " + nf(x,1,4) + "  y: " + nf(y,1,4) + "  z: " + nf(z,1,4), 10, 20);
}

// ===== Helper functions =====

// Draw X-Y-Z axes
void drawAxes(float len) {
  strokeWeight(4);

  // X-axis (Red)
  stroke(255, 0, 0);
  line(0, 0, 0, len, 0, 0);
  fill(255, 0, 0);
  text("X", len + 10, 0);

  // Y-axis (Green)
  stroke(0, 255, 0);
  line(0, 0, 0, 0, -len, 0);
  fill(0, 255, 0);
  text("Y", 0, -len - 10);

  // Z-axis (Blue)
  stroke(0, 0, 255);
  line(0, 0, 0, 0, 0, len);
  fill(0, 0, 255);
  text("Z", 0, 0, len + 10);

  strokeWeight(1);
}

// Quaternion → rotation matrix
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

// Read serial quaternion data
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
*/
/*
import processing.serial.*;
import processing.opengl.*;
import processing.core.*;

// Serial
Serial myPort;

// Quaternion values
float w = 1, x = 0, y = 0, z = 0;

// Euler angles (in degrees)
float roll = 0, pitch = 0, yaw = 0;

// 3D model
PShape body;

void setup() {
  size(1000, 1000, P3D);
  surface.setLocation(200, 100);   // position of the window
  println(Serial.list());
  myPort = new Serial(this, "COM8", 115200);  // change COM port if needed
  myPort.bufferUntil('\n');

  // Load your model (must be in the sketch folder)
  body = loadShape("scene.obj");  // <-- change this to your actual filename
  body.scale(4);                  // adjust scale as needed
  body.translate(0, 0, 0);

  lights();
  textSize(16);
  textAlign(LEFT);
}

void draw() {
  background(200);
  lights();
  
  translate(width / 2, height / 2 + 300, 0);  // Move model slightly down
  
  // Draw reference axes (before rotation)
  pushMatrix();
  drawAxes(200);  // axis length = 200
  popMatrix();

  // Normalize quaternion
  float mag = sqrt(w*w + x*x + y*y + z*z);
  if (mag > 0.0001) {
    w /= mag;
    x /= mag;
    y /= mag;
    z /= mag;
  }

  // Convert quaternion to rotation matrix
  float[][] R = quatToMatrix(w, x, y, z);
   
  // Apply rotation
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0, 
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0,       0,       0,       1
  );

  // Draw your 3D model
  shape(body);

  // === Convert quaternion to Euler angles (in degrees) ===
  float sinr_cosp = 2 * (w * x + y * z);
  float cosr_cosp = 1 - 2 * (x * x + y * y);
  roll = degrees(atan2(sinr_cosp, cosr_cosp));

  float sinp = 2 * (w * y - z * x);
  if (abs(sinp) >= 1)
    pitch = degrees((sinp >= 0 ? 1 : -1) * HALF_PI);  // clamp to ±90°
  else
    pitch = degrees(asin(sinp));

  float siny_cosp = 2 * (w * z + x * y);
  float cosy_cosp = 1 - 2 * (y * y + z * z);
  yaw = degrees(atan2(siny_cosp, cosy_cosp));

  // === Show quaternion and Euler values ===
  camera();
  fill(0);
  text("Quaternion:", 10, 20);
  text("w: " + nf(w,1,4) + "  x: " + nf(x,1,4) + 
       "  y: " + nf(y,1,4) + "  z: " + nf(z,1,4), 10, 40);

  text("Euler Angles (deg):", 10, 70);
  text("Roll (X): " + nf(roll,1,2) + 
       "   Pitch (Y): " + nf(pitch,1,2) + 
       "   Yaw (Z): " + nf(yaw,1,2), 10, 90);
}

// ===== Helper functions =====

// Draw X-Y-Z axes
void drawAxes(float len) {
  strokeWeight(4);

  // X-axis (Red)
  stroke(255, 0, 0);
  line(0, 0, 0, len, 0, 0);
  fill(255, 0, 0);
  text("X", len + 10, 0);

  // Y-axis (Green)
  stroke(0, 255, 0);
  line(0, 0, 0, 0, -len, 0);
  fill(0, 255, 0);
  text("Y", 0, -len - 10);

  // Z-axis (Blue)
  stroke(0, 0, 255);
  line(0, 0, 0, 0, 0, len);
  fill(0, 0, 255);
  text("Z", 0, 0, len + 10);

  strokeWeight(1);
}

// Quaternion → rotation matrix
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

// Read serial quaternion data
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
}*/

import processing.serial.*;
import processing.opengl.*;
import processing.core.*;

// Serial
Serial myPort;

// Quaternion values
float w = 1, x = 0, y = 0, z = 0;

// Euler angles calculated from quaternion
float roll = 0, pitch = 0, yaw = 0;

// Euler angles read directly from sensor
float sensorRoll = 0, sensorPitch = 0, sensorYaw = 0;

// 3D model
PShape body;

void setup() {
  size(1000, 1000, P3D);
  surface.setLocation(200, 100);   // window position
  println(Serial.list());
  myPort = new Serial(this, "COM8", 115200);  // change COM port if needed
  myPort.bufferUntil('\n');

  // Load model (place in sketch folder)
  body = loadShape("scene.obj");
  body.scale(4);
  body.translate(0, 0, 0);

  lights();
  textSize(16);
  textAlign(LEFT);
}

void draw() {
  background(200);
  lights();
  translate(width / 2, height / 2 + 300, 0);  

  // Draw reference axes (before rotation)
  pushMatrix();
  drawAxes(200);
  popMatrix();

  // Normalize quaternion
  float mag = sqrt(w*w + x*x + y*y + z*z);
  if (mag > 0.0001) {
    w /= mag;
    x /= mag;
    y /= mag;
    z /= mag;
  }

  // Convert quaternion to rotation matrix
  float[][] R = quatToMatrix(w, x, y, z);

  // Apply rotation to model
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0, 
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0,       0,       0,       1
  );

  // Draw 3D model
  shape(body);

  // === Convert quaternion to Euler angles (for comparison) ===
  float sinr_cosp = 2 * (w * x + y * z);
  float cosr_cosp = 1 - 2 * (x * x + y * y);
  roll = degrees(atan2(sinr_cosp, cosr_cosp));

  float sinp = 2 * (w * y - z * x);
  if (abs(sinp) >= 1)
    pitch = degrees((sinp >= 0 ? 1 : -1) * HALF_PI);
  else
    pitch = degrees(asin(sinp));

  float siny_cosp = 2 * (w * z + x * y);
  float cosy_cosp = 1 - 2 * (y * y + z * z);
  yaw = degrees(atan2(siny_cosp, cosy_cosp));

  // === Display text info ===
  camera();
  fill(0);
  text("Quaternion:", 10, 20);
  text("w: " + nf(w,1,4) + "  x: " + nf(x,1,4) + 
       "  y: " + nf(y,1,4) + "  z: " + nf(z,1,4), 10, 40);

  text("Calculated Euler (deg):", 10, 70);
  text("Roll: " + nf(roll,1,2) + "   Pitch: " + nf(pitch,1,2) + "   Yaw: " + nf(yaw,1,2), 10, 90);

  text("Sensor Euler (deg):", 10, 120);
  text("Roll: " + nf(sensorRoll,1,2) + "   Pitch: " + nf(sensorPitch,1,2) + "   Yaw: " + nf(sensorYaw,1,2), 10, 140);
}

// ===== Helper functions =====

void drawAxes(float len) {
  strokeWeight(4);

  // X-axis (Red)
  stroke(255, 0, 0);
  line(0, 0, 0, len, 0, 0);
  fill(255, 0, 0);
  text("X", len + 10, 0);

  // Y-axis (Green)
  stroke(0, 255, 0);
  line(0, 0, 0, 0, -len, 0);
  fill(0, 255, 0);
  text("Y", 0, -len - 10);

  // Z-axis (Blue)
  stroke(0, 0, 255);
  line(0, 0, 0, 0, 0, len);
  fill(0, 0, 255);
  text("Z", 0, 0, len + 10);

  strokeWeight(1);
}

// Quaternion → rotation matrix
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

// ===== Serial Reading =====
void serialEvent(Serial p) {
  String line = p.readStringUntil('\n');
  if (line == null) return;

  line = line.trim();

  // Parse quaternion line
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
      println("Quaternion parse error: " + e.getMessage());
    }
  }

  // Parse Euler line
else if (line.startsWith("Euler ->")) {
  try {
    // Clean line first
    line = line.replace("°", ""); // remove degree symbols
    line = line.replace(",", ""); // remove commas
    line = trim(line);

    // Use regex to capture the numbers after each label
    String headingStr = match(line, "Heading:\\s*([-+]?[0-9]*\\.?[0-9]+)")[1];
    String rollStr    = match(line, "Roll:\\s*([-+]?[0-9]*\\.?[0-9]+)")[1];
    String pitchStr   = match(line, "Pitch:\\s*([-+]?[0-9]*\\.?[0-9]+)")[1];

    // Convert to floats
    sensorYaw   = float(headingStr);
    sensorRoll  = float(rollStr);
    sensorPitch = float(pitchStr);
  } 
  catch (Exception e) {
    println("Euler parse error: " + e.getMessage());
  }
}
}
