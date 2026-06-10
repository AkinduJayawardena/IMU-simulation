import processing.serial.*;
import processing.opengl.*;
import java.util.regex.*;

Serial myPort;

float qw = 1, qx = 0, qy = 0, qz = 0;
PShape bodyModel;

// === Convert quaternion to 3×3 rotation matrix ===
float[][] quatToMatrix(float w, float x, float y, float z) {
  float[][] m = new float[3][3];
  m[0][0] = 1 - 2 * (y * y + z * z);
  m[0][1] = 2 * (x * y - z * w);
  m[0][2] = 2 * (x * z + y * w);
  
  m[1][0] = 2 * (x * y + z * w);
  m[1][1] = 1 - 2 * (x * x + z * z);
  m[1][2] = 2 * (y * z - x * w);
  
  m[2][0] = 2 * (x * z - y * w);
  m[2][1] = 2 * (y * z + x * w);
  m[2][2] = 1 - 2 * (x * x + y * y);
  return m;
}

void setup() {
  size(900, 700, P3D);
  println(Serial.list());
  // Select your Arduino port (try index [0] first)
  myPort = new Serial(this, Serial.list()[0], 115200);
  myPort.bufferUntil('\n');
  
  // Load your 3D model (OBJ or GLTF)
  bodyModel = loadShape("scene.obj");  // Replace with your file name
}

void draw() {
  background(50);
  lights();
  
  translate(width/2, height*0.8, 0);  // Position the model
  scale(200);  // Adjust scale to match your model size (try 1, 10, 100, etc.)
  
  float[][] R = quatToMatrix(qw, qx, qy, qz);

  // Apply quaternion rotation
  applyMatrix(
    R[0][0], R[0][1], R[0][2], 0,
    R[1][0], R[1][1], R[1][2], 0,
    R[2][0], R[2][1], R[2][2], 0,
    0, 0, 0, 1
  );
  
  shape(bodyModel);
}

// === Parse serial quaternion data ===
void serialEvent(Serial p) {
  String data = p.readStringUntil('\n');
  if (data != null) {
    data = trim(data);
    // Example: Quaternion -> w: 0.9750 x: -0.0090 y: -0.2210 z: -0.0070
    Pattern pat = Pattern.compile("w: ([\\-0-9\\.]+) x: ([\\-0-9\\.]+) y: ([\\-0-9\\.]+) z: ([\\-0-9\\.]+)");
    Matcher m = pat.matcher(data);
    if (m.find()) {
      qw = float(m.group(1));
      qx = float(m.group(2));
      qy = float(m.group(3));
      qz = float(m.group(4));
    }
  }
}
