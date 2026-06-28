import cv2
import numpy as np
import kociemba
import subprocess
import os

def get_color_name(bgr_pixel):
    """Converts a single pixel to HSV and classifies it by Hue"""
    hsv_pixel = cv2.cvtColor(np.uint8([[bgr_pixel]]), cv2.COLOR_BGR2HSV)[0][0]
    h, s, v = hsv_pixel

    if s < 60: return 'U' # White
    if h < 10 or h > 165: return 'R'  # Red
    elif 10 <= h < 22: return 'L'     # Orange
    elif 22 <= h < 38: return 'D'     # Yellow
    elif 38 <= h < 85: return 'F'     # Green
    elif 85 <= h < 140: return 'B'    # Blue
    return 'U' 

def inverse_alg(alg):
    """Reverses the optimal solution to get the scramble string"""
    moves = alg.split()
    inv_moves = []
    for m in reversed(moves):
        if len(m) == 1: inv_moves.append(m + "'")
        elif m[1] == "'": inv_moves.append(m[0])
        else: inv_moves.append(m)
    return " ".join(inv_moves)

def display_formatted_string(cube_str):
    """Prints the 54-char string in a readable 9-char face format"""
    faces = ["U (White)", "R (Red)", "F (Green)", "D (Yellow)", "L (Orange)", "B (Blue)"]
    print("\n--- SCANNED CUBE STATE ---")
    for i in range(6):
        face_colors = cube_str[i*9 : (i+1)*9]
        print(f"{faces[i]:<12} : {face_colors}")
    print("--------------------------\n")

def main():
    cap = cv2.VideoCapture(0)
    rect_size, spacing, start_x, start_y = 40, 10, 250, 150
    
    # NEW: Added explicit orientation instructions for the user!
    scan_steps = [
        {"face": "Up (White)", "instruction": "Make sure BLUE is pointing UP to ceiling"},
        {"face": "Right (Red)", "instruction": "Make sure WHITE is pointing UP"},
        {"face": "Front (Green)", "instruction": "Make sure WHITE is pointing UP"},
        {"face": "Down (Yellow)", "instruction": "Make sure GREEN is pointing UP"},
        {"face": "Left (Orange)", "instruction": "Make sure WHITE is pointing UP"},
        {"face": "Back (Blue)", "instruction": "Make sure WHITE is pointing UP"}
    ]
    
    current_face = 0
    full_cube_string = ""

    print("Opening Webcam... Please scan the 6 faces.")

    while current_face < 6:
        ret, frame = cap.read()
        if not ret: break
        # frame = cv2.flip(frame, 1) # uncomment for horizontal mirroring
        
        scanned_face_string = ""
        for row in range(3):
            for col in range(3):
                x = start_x + col * (rect_size + spacing)
                y = start_y + row * (rect_size + spacing)
                cx, cy = x + rect_size // 2, y + rect_size // 2
                
                pixel = frame[cy, cx]
                detected_color = get_color_name(pixel)
                scanned_face_string += detected_color
                
                cv2.rectangle(frame, (x, y), (x + rect_size, y + rect_size), (255, 255, 255), 2)
                cv2.circle(frame, (cx, cy), 3, (0, 0, 0), -1)
                cv2.putText(frame, detected_color, (x + 10, y + 25), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0,0,0), 2)

        # UI Text
        step_info = scan_steps[current_face]
        cv2.putText(frame, f"Scan Face: {step_info['face']}", (10, 40), cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
        cv2.putText(frame, step_info['instruction'], (10, 80), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)
        cv2.putText(frame, "Press SPACE to lock in face", (10, 115), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (255, 255, 255), 1)

        cv2.imshow("Rubik's Cube AI Scanner", frame)

        key = cv2.waitKey(1)
        if key == 27: # ESC
            cap.release()
            cv2.destroyAllWindows()
            return
        elif key == 32: # SPACE
            print(f"Captured {step_info['face']}: {scanned_face_string}")
            full_cube_string += scanned_face_string
            current_face += 1

    cap.release()
    cv2.destroyAllWindows()

    # --- HUMAN IN THE LOOP (Verification & Editing) ---
    while True:
        display_formatted_string(full_cube_string)
        print("Does this look correct? (Check your terminal)")
        print("Press [ENTER] to accept and solve.")
        print("OR type a corrected 54-character string to override.")
        
        user_input = input("\nInput: ").strip().upper()
        
        if user_input != "":
            full_cube_string = user_input

        if len(full_cube_string) != 54:
            print(f"\n[!] ERROR: String must be exactly 54 characters. Yours is {len(full_cube_string)}. Try again.")
            continue
            
        allowed_chars = set("URFDLB")
        if not all(c in allowed_chars for c in full_cube_string):
            print("\n[!] ERROR: String can only contain letters U, R, F, D, L, B. Try again.")
            continue

        try:
            print("\nValidating mathematical state...")
            optimal_solution = kociemba.solve(full_cube_string)
            scramble = inverse_alg(optimal_solution) + " "
            print(f"[SUCCESS] Valid Cube! Scramble mapped: {scramble}")
            break 
        except ValueError:
            print("\n[!] ERROR: Invalid cube state! The orientation of the pieces is impossible.")
            print("Please run the script again and carefully follow the orientation text in YELLOW on the screen.")
            print("Or manually type the corrected string below.")

    # --- SEND TO C++ ENGINE ---
    print("\nSending to C++ CFOP Engine...\n")
    
    executable = "solver.exe" if os.name == 'nt' else "./solver"
    try:
        subprocess.run([executable, scramble])
    except FileNotFoundError:
        print(f"\n[!] ERROR: C++ executable '{executable}' not found.")

if __name__ == "__main__":
    main()