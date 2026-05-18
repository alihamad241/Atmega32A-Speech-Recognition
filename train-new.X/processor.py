import serial
import serial.tools.list_ports
import time
import os

# Configuration
BAUD_RATE = 9600
WORDS = ["ON", "OFF", "START", "STOP", "LEFT", "RIGHT", "UP", "DOWN"]
SAMPLES_PER_WORD = 2
TOTAL_FRAMES = 62

def find_serial_port():
    ports = list(serial.tools.list_ports.comports())
    if not ports:
        print("No serial ports found!")
        return None
    
    print("Available ports:")
    for i, port in enumerate(ports):
        print(f"{i}: {port.device} - {port.description}")
    
    if len(ports) == 1:
        print(f"Auto-selecting {ports[0].device}")
        return ports[0].device
    
    while True:
        try:
            choice = input(f"Select port (0-{len(ports)-1}): ")
            choice = int(choice)
            if 0 <= choice < len(ports):
                return ports[choice].device
        except ValueError:
            pass

def collect_sample(ser, word, sample_num):
    print(f"Prepare to say '{word}' (Sample {sample_num+1}/{SAMPLES_PER_WORD})...")
    features = []
    started = False
    while True:
        line = ser.readline().decode('ascii', errors='ignore').strip()
        if "START_DATA" in line:
            started = True
            features = []
            continue
        if "END_DATA" in line:
            if len(features) == TOTAL_FRAMES:
                return features
            else:
                print(f"Warning: Got {len(features)} frames, expected {TOTAL_FRAMES}. Retrying...")
                features = []
                started = False
                continue
        if started:
            try:
                e, z = map(int, line.split(','))
                features.append((e, z))
            except:
                pass

def main():
    port = find_serial_port()
    if not port:
        return

    try:
        ser = serial.Serial(port, BAUD_RATE, timeout=2)
    except Exception as e:
        print(f"Error opening serial port: {e}")
        return

    all_samples = [] # List of (word_index, features)

    for word_idx, word in enumerate(WORDS):
        for i in range(SAMPLES_PER_WORD):
            sample = collect_sample(ser, word, i)
            all_samples.append((word_idx, sample))
            print(f"Sample {i+1} captured.")

    # Generate templates.h
    with open("templates.h", "w") as f:
        f.write("#ifndef TEMPLATES_H\n#define TEMPLATES_H\n\n")
        f.write("#include <avr/pgmspace.h>\n\n")
        f.write(f"#define TOTAL_FRAMES {TOTAL_FRAMES}\n")
        f.write(f"#define NUM_TEMPLATES {len(all_samples)}\n")
        f.write(f"#define NUM_WORDS {len(WORDS)}\n\n")
        
        # Write individual arrays
        for i, (word_idx, features) in enumerate(all_samples):
            word = WORDS[word_idx]
            f.write(f"const uint16_t template_{i}_energy[] PROGMEM = {{")
            f.write(", ".join(str(x[0]) for x in features))
            f.write("};\n")
            f.write(f"const uint8_t template_{i}_zcr[] PROGMEM = {{")
            f.write(", ".join(str(x[1]) for x in features))
            f.write("};\n\n")
            
        # Write pointers to arrays
        f.write("const uint16_t* const templates_energy[] PROGMEM = {\n")
        f.write(", ".join(f"template_{i}_energy" for i in range(len(all_samples))))
        f.write("\n};\n\n")
        
        f.write("const uint8_t* const templates_zcr[] PROGMEM = {\n")
        f.write(", ".join(f"template_{i}_zcr" for i in range(len(all_samples))))
        f.write("\n};\n\n")
        
        # Map each template to its word index
        f.write("const uint8_t template_to_word_map[] PROGMEM = {\n")
        f.write(", ".join(str(s[0]) for s in all_samples))
        f.write("\n};\n\n")
        
        # Word names (in Flash)
        for i, word in enumerate(WORDS):
            f.write(f"const char name_{i}[] PROGMEM = \"{word}\";\n")
            
        f.write("\nconst char* const word_names[] PROGMEM = {\n")
        f.write(", ".join(f"name_{i}" for i in range(len(WORDS))))
        f.write("\n};\n\n")
        
        f.write("#endif\n")

    print("templates.h generated successfully!")
    ser.close()

if __name__ == "__main__":
    main()
