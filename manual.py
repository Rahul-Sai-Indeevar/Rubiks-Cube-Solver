import subprocess
import os
import kociemba
import urllib.parse
import webbrowser
import re

def inverse_alg(alg):
    moves = alg.split()
    inv_moves = []
    for m in reversed(moves):
        if len(m) == 1: inv_moves.append(m + "'")
        elif m[1] == "'": inv_moves.append(m[0])
        else: inv_moves.append(m)
    return " ".join(inv_moves)

def print_ascii_map():
    print("""
                       UP (White)
                       00 01 02
                       03 04 05
                       06 07 08
    LEFT (Orange)     FRONT (Green)     RIGHT (Red)       BACK (Blue)
    36 37 38          18 19 20          09 10 11          45 46 47
    39 40 41          21 22 23          12 13 14          48 49 50
    42 43 44          24 25 26          15 16 17          51 52 53
                      DOWN (Yellow)
                      27 28 29
                      30 31 32
                      33 34 35
    """)
    print("Format: Type the 54 characters in order 00 to 53.")

def main():
    print_ascii_map()
    
    while True:
        cube_str = input("Enter 54-char string: ").strip().upper()
        
        if len(cube_str) != 54:
            print(f"Error: String is {len(cube_str)} characters long. Must be 54.")
            continue
            
        try:
            print("Validating state...")
            optimal_solution = kociemba.solve(cube_str)
            scramble = inverse_alg(optimal_solution) + " "
            print(f"[SUCCESS] Scramble mapped: {scramble}\n")
            break
        except ValueError:
            print("[!] Invalid state! Check your pieces against the ASCII map above.")

    executable = "solver.exe" if os.name == 'nt' else "./solver"
    try:
        print("Executing C++ Engine...\n")
        
        # 1. Run C++ and CAPTURE the output instead of just printing it
        result = subprocess.run([executable, scramble], capture_output=True, text=True)
        
        # Print the C++ output to the terminal so you can still read it
        print(result.stdout)
        
        # 2. Extract the Final Solution from the output
        lines = result.stdout.split('\n')
        final_solution = ""
        for i, line in enumerate(lines):
            if "FINAL CFOP SOLUTION" in line:
                final_solution = lines[i+1].strip()
                break
                
        # 3. Clean up the string (remove any lingering [Error] or [Dict] tags using regex)
        clean_alg = re.sub(r'\[.*?\]', '', final_solution).strip()
        
        if clean_alg:
            print(f"\nLaunching 3D Animation...")
            # 4. Generate the alg.cubing.net URL
            setup_encoded = urllib.parse.quote(scramble)
            alg_encoded = urllib.parse.quote(clean_alg)
            
            # Create the URL (title is optional, just makes it look nice)
            url = f"https://alg.cubing.net/?setup={setup_encoded}&alg={alg_encoded}&title=My%20AI%20Solver"
            
            # 5. Automatically open the user's default web browser!
            webbrowser.open(url)
        else:
            print("\nCould not parse final solution for animation.")

    except FileNotFoundError:
        print(f"Error: Could not find C++ executable '{executable}'")

if __name__ == "__main__":
    main()
    
    # FRUFULBUBUUFBRDUDRDBLLFLLBLFDFUDLDFBRURDLFLRDRBDRBFURB