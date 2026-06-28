#include <iostream>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <queue>

class Cube {
public:
    uint64_t corners;
    uint64_t edges;

    Cube() { reset(); }

    void reset() {
        corners = 0; edges = 0;
        for (int i = 0; i < 8; i++) set_corner(i, i);
        for (int i = 0; i < 12; i++) set_edge(i, i);
    }

    inline uint8_t get_corner(int index) const { return (corners >> (index * 5)) & 0x1F; }
    inline void set_corner(int index, uint8_t val) {
        corners &= ~(0x1FULL << (index * 5));
        corners |= ((uint64_t)val << (index * 5));
    }
    inline uint8_t get_edge(int index) const { return (edges >> (index * 5)) & 0x1F; }
    inline void set_edge(int index, uint8_t val) {
        edges &= ~(0x1FULL << (index * 5));
        edges |= ((uint64_t)val << (index * 5));
    }

    int get_corner_position(int corner_id) const {
        for (int i = 0; i < 8; i++) if ((get_corner(i) & 0x07) == corner_id) return i;
        return -1;
    }
    int get_edge_position(int edge_id) const {
        for (int i = 0; i < 12; i++) if ((get_edge(i) & 0x0F) == edge_id) return i;
        return -1;
    }

    void cycle_corners(int c1, int c2, int c3, int c4) {
        uint8_t temp = get_corner(c4);
        set_corner(c4, get_corner(c3)); set_corner(c3, get_corner(c2));
        set_corner(c2, get_corner(c1)); set_corner(c1, temp);
    }
    void cycle_edges(int e1, int e2, int e3, int e4) {
        uint8_t temp = get_edge(e4);
        set_edge(e4, get_edge(e3)); set_edge(e3, get_edge(e2));
        set_edge(e2, get_edge(e1)); set_edge(e1, temp);
    }

    inline uint8_t twist_corner(uint8_t piece, int twist) {
        uint8_t id = piece & 0x07;
        uint8_t ori = (piece >> 3) & 0x03;
        return id | (((ori + twist) % 3) << 3);
    }
    inline uint8_t flip_edge(uint8_t edge_val) { return edge_val ^ 0x10; }

    void turn_U() { cycle_corners(0, 1, 2, 3); cycle_edges(0, 1, 2, 3); }
    void turn_U_prime() { cycle_corners(3, 2, 1, 0); cycle_edges(3, 2, 1, 0); }
    
    // SAFE TURNS: Variables cached before overwriting!
    void turn_R() {
        uint8_t urf = get_corner(0), ubr = get_corner(3), drb = get_corner(7), dfr = get_corner(4);
        set_corner(3, twist_corner(urf, 1)); set_corner(7, twist_corner(ubr, 2));
        set_corner(4, twist_corner(drb, 1)); set_corner(0, twist_corner(dfr, 2));
        cycle_edges(0, 11, 4, 8);
    }
    void turn_R_prime() {
        uint8_t urf = get_corner(0), ubr = get_corner(3), drb = get_corner(7), dfr = get_corner(4);
        set_corner(0, twist_corner(ubr, 2)); set_corner(4, twist_corner(urf, 1));
        set_corner(7, twist_corner(dfr, 2)); set_corner(3, twist_corner(drb, 1));
        cycle_edges(8, 4, 11, 0);
    }
    void turn_D() { cycle_corners(7, 6, 5, 4); cycle_edges(7, 6, 5, 4); }
    void turn_D_prime() { cycle_corners(4, 5, 6, 7); cycle_edges(4, 5, 6, 7); }
    
    void turn_L() {
        uint8_t ufl = get_corner(1), ulb = get_corner(2), dbl = get_corner(6), dlf = get_corner(5);
        set_corner(5, twist_corner(ufl, 1)); set_corner(1, twist_corner(ulb, 2));
        set_corner(2, twist_corner(dbl, 1)); set_corner(6, twist_corner(dlf, 2));
        cycle_edges(2, 9, 6, 10);
    }
    void turn_L_prime() {
        uint8_t ufl = get_corner(1), ulb = get_corner(2), dbl = get_corner(6), dlf = get_corner(5);
        set_corner(1, twist_corner(dlf, 2)); set_corner(2, twist_corner(ufl, 1));
        set_corner(6, twist_corner(ulb, 2)); set_corner(5, twist_corner(dbl, 1));
        cycle_edges(10, 6, 9, 2);
    }
    void turn_F() {
        uint8_t urf = get_corner(0), ufl = get_corner(1), dlf = get_corner(5), dfr = get_corner(4);
        set_corner(0, twist_corner(ufl, 1)); set_corner(4, twist_corner(urf, 2)); 
        set_corner(5, twist_corner(dfr, 1)); set_corner(1, twist_corner(dlf, 2)); 
        uint8_t uf = get_edge(1), fl = get_edge(9), df = get_edge(5), fr = get_edge(8);
        set_edge(8, flip_edge(uf)); set_edge(5, flip_edge(fr)); 
        set_edge(9, flip_edge(df)); set_edge(1, flip_edge(fl)); 
    }
    void turn_F_prime() {
        uint8_t urf = get_corner(0), ufl = get_corner(1), dlf = get_corner(5), dfr = get_corner(4);
        set_corner(1, twist_corner(urf, 1)); set_corner(5, twist_corner(ufl, 2));
        set_corner(4, twist_corner(dlf, 1)); set_corner(0, twist_corner(dfr, 2));
        uint8_t uf = get_edge(1), fl = get_edge(9), df = get_edge(5), fr = get_edge(8);
        set_edge(9, flip_edge(uf)); set_edge(5, flip_edge(fl));
        set_edge(8, flip_edge(df)); set_edge(1, flip_edge(fr));
    }
    void turn_B() {
        uint8_t ubr = get_corner(3), ulb = get_corner(2), dbl = get_corner(6), drb = get_corner(7);
        set_corner(2, twist_corner(ubr, 1)); set_corner(6, twist_corner(ulb, 2));
        set_corner(7, twist_corner(dbl, 1)); set_corner(3, twist_corner(drb, 2));
        uint8_t ub = get_edge(3), bl = get_edge(10), db = get_edge(7), br = get_edge(11);
        set_edge(10, flip_edge(ub)); set_edge(7, flip_edge(bl));
        set_edge(11, flip_edge(db)); set_edge(3, flip_edge(br));
    }
    void turn_B_prime() {
        uint8_t ubr = get_corner(3), ulb = get_corner(2), dbl = get_corner(6), drb = get_corner(7);
        set_corner(3, twist_corner(ulb, 2)); set_corner(7, twist_corner(ubr, 1));
        set_corner(6, twist_corner(drb, 2)); set_corner(2, twist_corner(dbl, 1));
        uint8_t ub = get_edge(3), bl = get_edge(10), db = get_edge(7), br = get_edge(11);
        set_edge(11, flip_edge(ub)); set_edge(7, flip_edge(br));
        set_edge(10, flip_edge(db)); set_edge(3, flip_edge(bl));
    }
};

struct SearchNode { Cube state; int depth; int last_move; int moves_taken[12]; };

bool is_cross_solved(const Cube& c) {
    if (c.get_edge(4) != 4) return false;
    if (c.get_edge(5) != 5) return false;
    if (c.get_edge(6) != 6) return false;
    if (c.get_edge(7) != 7) return false;
    return true;
}

bool is_redundant(int last_move, int current_move) {
    if (last_move == -1) return false;
    int lf = last_move / 3, cf = current_move / 3;
    if (lf == cf) return true;
    if ((lf == 0 && cf == 1) || (lf == 2 && cf == 3) || (lf == 4 && cf == 5)) return true;
    return false;
}

Cube apply_move(Cube c, int move_id) {
    switch (move_id) {
        case 0: c.turn_U(); break;  case 1: c.turn_U_prime(); break;  case 2: c.turn_U(); c.turn_U(); break;
        case 3: c.turn_D(); break;  case 4: c.turn_D_prime(); break;  case 5: c.turn_D(); c.turn_D(); break;
        case 6: c.turn_R(); break;  case 7: c.turn_R_prime(); break;  case 8: c.turn_R(); c.turn_R(); break;
        case 9: c.turn_L(); break;  case 10: c.turn_L_prime(); break; case 11: c.turn_L(); c.turn_L(); break;
        case 12: c.turn_F(); break; case 13: c.turn_F_prime(); break; case 14: c.turn_F(); c.turn_F(); break;
        case 15: c.turn_B(); break; case 16: c.turn_B_prime(); break; case 17: c.turn_B(); c.turn_B(); break;
    }
    return c;
}

std::string get_move_name(int move_id) {
    const std::string names[18] = {"U ", "U' ", "U2 ", "D ", "D' ", "D2 ", "R ", "R' ", "R2 ", "L ", "L' ", "L2 ", "F ", "F' ", "F2 ", "B ", "B' ", "B2 "};
    return names[move_id];
}

void apply_sequence(Cube& c, std::string move_sequence) {
    std::stringstream ss(move_sequence); std::string move;
    int U = 0, D = 3, R = 6, L = 9, F = 12, B = 15;
    auto rot_x = [&]() { int tmp = U; U = F; F = D; D = B; B = tmp; };
    auto rot_x_prime = [&]() { int tmp = U; U = B; B = D; D = F; F = tmp; };
    auto rot_y = [&]() { int tmp = F; F = R; R = B; B = L; L = tmp; };
    auto rot_y_prime = [&]() { int tmp = F; F = L; L = B; B = R; R = tmp; };
    auto rot_z = [&]() { int tmp = U; U = L; L = D; D = R; R = tmp; };
    auto rot_z_prime = [&]() { int tmp = U; U = R; R = D; D = L; L = tmp; };

    while (ss >> move) {
        if (move == "U") c = apply_move(c, U); else if (move == "U'") c = apply_move(c, U + 1); else if (move == "U2") c = apply_move(c, U + 2);
        else if (move == "D") c = apply_move(c, D); else if (move == "D'") c = apply_move(c, D + 1); else if (move == "D2") c = apply_move(c, D + 2);
        else if (move == "R") c = apply_move(c, R); else if (move == "R'") c = apply_move(c, R + 1); else if (move == "R2") c = apply_move(c, R + 2);
        else if (move == "L") c = apply_move(c, L); else if (move == "L'") c = apply_move(c, L + 1); else if (move == "L2") c = apply_move(c, L + 2);
        else if (move == "F") c = apply_move(c, F); else if (move == "F'") c = apply_move(c, F + 1); else if (move == "F2") c = apply_move(c, F + 2);
        else if (move == "B") c = apply_move(c, B); else if (move == "B'") c = apply_move(c, B + 1); else if (move == "B2") c = apply_move(c, B + 2);
        else if (move == "x") rot_x(); else if (move == "x'") rot_x_prime(); else if (move == "x2") { rot_x(); rot_x(); }
        else if (move == "y") rot_y(); else if (move == "y'") rot_y_prime(); else if (move == "y2") { rot_y(); rot_y(); }
        else if (move == "z") rot_z(); else if (move == "z'") rot_z_prime(); else if (move == "z2") { rot_z(); rot_z(); }
        else if (move == "r") { c = apply_move(c, L); rot_x(); } else if (move == "r'") { c = apply_move(c, L + 1); rot_x_prime(); } else if (move == "r2") { c = apply_move(c, L + 2); rot_x(); rot_x(); }
        else if (move == "l") { c = apply_move(c, R + 1); rot_x_prime(); } else if (move == "l'") { c = apply_move(c, R); rot_x(); }
        else if (move == "f") { c = apply_move(c, B); rot_z(); } else if (move == "f'") { c = apply_move(c, B + 1); rot_z_prime(); }
        else if (move == "M") { c = apply_move(c, L + 1); c = apply_move(c, R); rot_x_prime(); }
        else if (move == "M'") { c = apply_move(c, L); c = apply_move(c, R + 1); rot_x(); }
        else if (move == "M2") { c = apply_move(c, L + 2); c = apply_move(c, R + 2); rot_x(); rot_x(); }
    }
}

uint32_t get_cross_state(const Cube& c) {
    uint32_t state = 0; int targets[] = {4, 5, 6, 7};
    for (int i = 0; i < 4; i++) {
        int pos = c.get_edge_position(targets[i]);
        int ori = (c.get_edge(pos) >> 4) & 1;
        state |= (pos << (i * 5)); state |= (ori << (i * 5 + 4));
    }
    return state;
}

std::string solve_cross(Cube& current_state) {
    std::queue<SearchNode> q; SearchNode start_node;
    start_node.state = current_state; start_node.depth = 0; start_node.last_move = -1; q.push(start_node);
    std::vector<bool> visited(1048576, false); visited[get_cross_state(current_state)] = true;

    while (!q.empty()) {
        SearchNode current = q.front(); q.pop();
        if (is_cross_solved(current.state)) {
            current_state = current.state; std::string sol = "";
            for (int i = 0; i < current.depth; i++) sol += get_move_name(current.moves_taken[i]);
            return sol;
        }
        if (current.depth >= 10) continue; 
        for (int i = 0; i < 18; i++) {
            if (is_redundant(current.last_move, i)) continue;
            Cube next_state = apply_move(current.state, i);
            uint32_t hash = get_cross_state(next_state);
            if (!visited[hash]) {
                visited[hash] = true; SearchNode next_node;
                next_node.state = next_state; next_node.depth = current.depth + 1; next_node.last_move = i;
                for (int j = 0; j < current.depth; j++) next_node.moves_taken[j] = current.moves_taken[j];
                next_node.moves_taken[current.depth] = i; q.push(next_node);
            }
        }
    }
    return "Error: Cross BFS Failed";
}

// ---------------------2.F2L (IDDFS with PERFECT EXTRACTION)---------------------------
bool iddfs_f2l(Cube c, int depth, int last_move, const std::vector<int>& allowed, const std::vector<int>& tc, const std::vector<int>& te, std::vector<int>& path, Cube& solved_state) {
    if (depth == 0) {
        if (!is_cross_solved(c)) return false;
        for (size_t i = 0; i < tc.size(); i++) {
            if (c.get_corner(tc[i]) != tc[i] || c.get_edge(te[i]) != te[i]) return false;
        }
        solved_state = c;
        return true;
    }
    for (int m : allowed) {
        if (is_redundant(last_move, m)) continue;
        path.push_back(m);
        if (iddfs_f2l(apply_move(c, m), depth - 1, m, allowed, tc, te, path, solved_state)) return true;
        path.pop_back();
    }
    return false;
}

std::string solve_F2L_slot(Cube& current_state, int corner_id, int edge_id, std::vector<int> target_corners, std::vector<int> target_edges, std::vector<int> allowed_moves) {
    std::string setup_moves = "";
    
    // 1. EXTRACT CORNER (If in bottom layer and not perfectly solved)
    int c_pos = current_state.get_corner_position(corner_id);
    if (c_pos >= 4) {
        bool twisted = (current_state.get_corner(c_pos) >> 3) != 0;
        if (c_pos != corner_id || twisted) {
            if (c_pos == 4) { apply_sequence(current_state, "R U R' "); setup_moves += "R U R' "; }
            else if (c_pos == 5) { apply_sequence(current_state, "L' U L "); setup_moves += "L' U L "; }
            else if (c_pos == 6) { apply_sequence(current_state, "L U L' "); setup_moves += "L U L' "; }
            else if (c_pos == 7) { apply_sequence(current_state, "R' U R "); setup_moves += "R' U R "; }
        }
    }
    
    // 2. EXTRACT EDGE (Re-calculate position because corner extraction might have moved it!)
    int e_pos = current_state.get_edge_position(edge_id);
    if (e_pos >= 8) {
        bool flipped = (current_state.get_edge(e_pos) >> 4) != 0;
        if (e_pos != edge_id || flipped) {
            if (e_pos == 8) { apply_sequence(current_state, "R U R' "); setup_moves += "R U R' "; }
            else if (e_pos == 9) { apply_sequence(current_state, "L' U L "); setup_moves += "L' U L "; }
            else if (e_pos == 10) { apply_sequence(current_state, "L U L' "); setup_moves += "L U L' "; }
            else if (e_pos == 11) { apply_sequence(current_state, "R' U R "); setup_moves += "R' U R "; }
        }
    }

    // 3. IDDFS SEARCH (Safe up to Depth 11 without memory explosion)
    std::vector<int> path;
    Cube solved_state;
    
    for (int depth = 0; depth <= 11; depth++) {
        if (iddfs_f2l(current_state, depth, -1, allowed_moves, target_corners, target_edges, path, solved_state)) {
            current_state = solved_state;
            for (int m : path) setup_moves += get_move_name(m);
            return setup_moves;
        }
    }
    return "[Error: F2L piece stuck]";
}

std::string inverse_alg(std::string alg) {
    std::stringstream ss(alg); std::string move; std::vector<std::string> moves;
    while (ss >> move) {
        if (move.length() == 1) moves.push_back(move + "'");      
        else if (move[1] == '\'') moves.push_back(move.substr(0, 1)); 
        else moves.push_back(move);                               
    }
    std::reverse(moves.begin(), moves.end());
    std::string inv = ""; for (std::string m : moves) inv += m + " "; return inv;
}

std::string get_OLL_signature(const Cube& c) {
    std::string sig = "";
    sig += std::to_string((c.get_corner(0) >> 3) & 0x03) + std::to_string((c.get_corner(1) >> 3) & 0x03) + std::to_string((c.get_corner(2) >> 3) & 0x03) + std::to_string((c.get_corner(3) >> 3) & 0x03) + "_";
    sig += std::to_string((c.get_edge(0) >> 4) & 0x01) + std::to_string((c.get_edge(1) >> 4) & 0x01) + std::to_string((c.get_edge(2) >> 4) & 0x01) + std::to_string((c.get_edge(3) >> 4) & 0x01);
    return sig;
}

std::string solve_OLL(Cube& current_state) {
    static std::unordered_map<std::string, std::string> oll_algs;
    static bool initialized = false;
    if (!initialized) {
        auto add_oll = [&](std::string alg) { Cube temp; apply_sequence(temp, inverse_alg(alg)); oll_algs[get_OLL_signature(temp)] = alg; };
        
        // The one that failed last time!
        add_oll("R U2 R' U' R U' R' "); 
        add_oll("r U R' U R U2 r' ");
        
        add_oll("f R U R' U' f' U F R U R' U' F' ");
        add_oll("R U2 R2 F R F' U2 R' F R F' "); add_oll("F R U R' U' F' f R U R' U' f' ");       
        add_oll("y' f R U R' U' f' U' F R U R' U' F' "); add_oll("y' R' F2 R2 U2 R' F' R U2 R2 F2 R ");   
        add_oll("r' U2 R U R' U r "); add_oll("r U2 R' U' R U' r' ");                  
        add_oll("y2 r' U' R U' R' U2 r ");               
        add_oll("y R U R' U' R' F R2 U R' U' F' "); add_oll("R U R' U R' F R F' R U2 R' ");          
        add_oll("M R U R' U R U2 R' U M' "); add_oll("y' M' R' U' R U' R' U2 R U' M ");       
        add_oll("r U' r' U' r U r' F' U F "); add_oll("R' F R U R' F' R F U' F' ");            
        add_oll("r' U' r R' U' R U r' U r "); add_oll("r U r' R U R' U' r U' r' ");            
        add_oll("R U R' U R' F R F' U2 R' F R F' "); add_oll("y R U2 R2 F R F' U2 M' U R U' r' ");    
        add_oll("M U R U R' U' M' R' F R F' "); add_oll("r U R' U' M2 U R U' R' U' M' ");        
        add_oll("R U R' U R U' R' U R U2 R' "); add_oll("R U2 R2 U' R2 U' R2 U2 R ");            
        add_oll("R2 D R' U2 R D' R' U2 R' "); add_oll("r U R' U' r' F R F' ");                 
        add_oll("R U2 R D R' U2 R D' R2 "); add_oll("y R U2 R' U' R U' R' ");                
        add_oll("R U R' U R U2 R' "); add_oll("r U R' U' M U R U' R' "); 
        add_oll("y R U R' U' R U' R' F' U' F R U R' "); add_oll("y2 F U R U2 R' U' R U2 R' U' F' ");    
        add_oll("R' U' F U R U' R' F' R "); add_oll("y2 L U F' U' L' U L F L' ");           
        add_oll("R U R' U' R' F R F' "); add_oll("y2 R U R2 U' R' F R U R U' F' ");      
        add_oll("R U2 R2 F R F' R U2 R' "); add_oll("y2 L' U' L U' L' U L U L F' L' F ");   
        add_oll("F R' F' R U R U' R' "); add_oll("R U R' U R U' R' U' R' F R F' ");      
        add_oll("y L F' L' U' L U F U' L' "); add_oll("y R' F R U R' U' F' U R ");            
        add_oll("y2 R U R' U R U2 R' F R U R' U' F' "); add_oll("R' U' R U' R' U2 R F R U R' U' F' ");  
        add_oll("y R' U' F' U F R "); add_oll("f R U R' U' f' ");                     
        add_oll("F R U R' U' F' "); add_oll("R' U' R' F R F' U R ");                
        add_oll("F' L' U' L U L' U' L U F "); add_oll("F R U R' U' R U R' U' F' ");           
        add_oll("y2 r U' r2 U r2 U r2 U' r "); add_oll("r' U r2 U' r2 U' r2 U r' ");           
        add_oll("f R U R' U' R U R' U' f' "); add_oll("y2 R' F' U' F U' R U R' U R ");        
        add_oll("r' U' R U' R' U R U' R' U2 r "); add_oll("r U R' U R U' R' U R U2 r' ");         
        add_oll("R U2 R2 U' R U' R' U2 F R F' "); add_oll("r U r' U R U' R' U R U' R' r U' r' "); 
        add_oll("R U R' U' M' U R U' r' ");             
        initialized = true;
    }
    std::string pre_auf = "";
    for (int i = 0; i < 4; i++) {
        std::string sig = get_OLL_signature(current_state);
        if (oll_algs.find(sig) != oll_algs.end()) {
            std::string alg = oll_algs[sig]; apply_sequence(current_state, alg); return pre_auf + alg;
        }
        current_state = apply_move(current_state, 0); 
        if (i == 0) pre_auf = "U "; else if (i == 1) pre_auf = "U2 "; else if (i == 2) pre_auf = "U' ";
    }
    return "[OLL Not in Dict: " + get_OLL_signature(current_state) + "]";
}

std::string get_PLL_signature(const Cube& c) {
    std::string sig = "";
    sig += std::to_string(c.get_corner(0) & 0x07) + std::to_string(c.get_corner(1) & 0x07) + std::to_string(c.get_corner(2) & 0x07) + std::to_string(c.get_corner(3) & 0x07) + "_";
    sig += std::to_string(c.get_edge(0) & 0x0F) + std::to_string(c.get_edge(1) & 0x0F) + std::to_string(c.get_edge(2) & 0x0F) + std::to_string(c.get_edge(3) & 0x0F);
    return sig;
}

std::string solve_PLL(Cube& current_state) {
    static std::unordered_map<std::string, std::string> pll_algs;
    static bool initialized = false;
    
    if (!initialized) {
        auto add_pll = [&](std::string alg) { 
            // Map all 4 possible post-AUF alignments for this algorithm!
            for (int j = 0; j < 4; j++) {
                Cube temp; 
                if (j == 1) temp.turn_U(); 
                else if (j == 2) { temp.turn_U(); temp.turn_U(); }
                else if (j == 3) temp.turn_U_prime();
                
                apply_sequence(temp, inverse_alg(alg)); 
                pll_algs[get_PLL_signature(temp)] = alg; 
            }
        };
        
        // --- ALL 21 PLL ALGORITHMS ---
        add_pll("x R' U R' D2 R U' R' D2 R2 x' ");                                  // Aa-Perm
        add_pll("x R2 D2 R U R' D2 R U' R x' ");                                    // Ab-Perm
        add_pll("y x' R U' R' D R U R' D' R U R' D R U' R' D' x ");                 // E-Perm
        add_pll("y R' U' F' R U R' U' R' F R2 U' R' U' R U R' U R ");               // F-Perm
        add_pll("R2 U R' U R' U' R U' R2 D U' R' U R D' ");                         // Ga-Perm
        add_pll("R' U' R U D' R2 U R' U R U' R U' R2 D ");                          // Gb-Perm
        add_pll("R2 U' R U' R U R' U R2 D' U R U' R' D ");                          // Gc-Perm
        add_pll("R U R' U' D R2 U' R U' R' U R' U R2 D' ");                         // Gd-Perm
        add_pll("M2 U' M2 U2 M2 U' M2 ");                                           // H-Perm
        add_pll("R' U L' U2 R U' R' U2 R L ");                                      // Ja-Perm
        add_pll("R U R' F' R U R' U' R' F R2 U' R' U' ");                           // Jb-Perm
        add_pll("R U R' U R U R' F' R U R' U' R' F R2 U' R' U2 R U' R' ");          // Na-Perm
        add_pll("R' U R U' R' F' U' F R U R' F R' F' R U' R ");                     // Nb-Perm
        add_pll("y R U' R' U' R U R D R' U' R D' R' U2 R' ");                       // Ra-Perm
        add_pll("R' U2 R U2 R' F R U R' U' R' F' R2 ");                             // Rb-Perm
        add_pll("R U R' U' R' F R2 U' R' U' R U R' F' ");                           // T-Perm
        add_pll("M2 U M U2 M' U M2 ");                                              // Ua-Perm
        add_pll("M2 U' M U2 M' U' M2 ");                                            // Ub-Perm
        add_pll("R' U R' U' y x2 R' U R' U' R2 x U' R' U R U2 x' ");                // V-Perm (Safe version)
        add_pll("R' U R' U' R D' R' D R' U D' R2 U' R2 D R2 ");                     // V-Perm (Alt)
        add_pll("F R U' R' U' R U R' F' R U R' U' R' F R F' ");                     // Y-Perm
        add_pll("M2 U M2 U M' U2 M2 U2 M' ");                                       // Z-Perm
        
        initialized = true;
    }

    std::string pre_auf = "";
    for (int i = 0; i < 4; i++) {
        std::string sig = get_PLL_signature(current_state);
        
        // If the signature matches our dictionary!
        if (pll_algs.find(sig) != pll_algs.end()) {
            std::string alg = pll_algs[sig]; 
            apply_sequence(current_state, alg);
            
            // --- THE MEMORY-SAFE POST-AUF FIX ---
            std::string post_auf = "";
            for (int u = 0; u < 4; u++) {
                // & 0x07 ensures we ONLY look at the piece ID (0), ignoring orientation!
                if ((current_state.get_corner(0) & 0x07) == 0) break;
                
                current_state = apply_move(current_state, 0); // Apply U turn
                if (u == 0) post_auf = "U ";
                else if (u == 1) post_auf = "U2 ";
                else if (u == 2) post_auf = "U' ";
            }
            return pre_auf + alg + post_auf;
        }
        
        // If no match, adjust the U face and try again
        current_state = apply_move(current_state, 0);
        if (i == 0) pre_auf = "U "; 
        else if (i == 1) pre_auf = "U2 "; 
        else if (i == 2) pre_auf = "U' ";
    }
    
    // If the cube is already solved (no PLL needed)
    if (get_PLL_signature(current_state) == "0123_0123") return pre_auf;
    
    return "[PLL Not in Dict: " + get_PLL_signature(current_state) + "]";
}

int main(int argc, char *argv[])
{
    Cube cube;
    std::string scramble = "";

    // If Python passes a string via the command line, use it!
    if (argc > 1)
    {
        scramble = argv[1];
    }
    else
    {
        // Fallback default if you just run it normally
        scramble = "R U2 F' R U2 B2 D' L' F' R2 B' D2 U2 L' B' D' R' F ";
    }

    std::cout << "C++ Engine Received Scramble: " << scramble << "\n";
    apply_sequence(cube, scramble);

    std::cout << "Solving Cross...\n";
    std::string cross_sol = solve_cross(cube);
    std::cout << "Cross: " << cross_sol << "\n";

    std::cout << "Solving F2L 1 (FR)...\n";
    std::string f2l_1 = solve_F2L_slot(cube, 4, 8, {4}, {8}, {0, 1, 2, 6, 7, 8, 12, 13, 14});
    std::cout << "FR: " << f2l_1 << "\n";

    std::cout << "Solving F2L 2 (FL)...\n";
    std::string f2l_2 = solve_F2L_slot(cube, 5, 9, {4, 5}, {8, 9}, {0, 1, 2, 12, 13, 14, 9, 10, 11});
    std::cout << "FL: " << f2l_2 << "\n";

    std::cout << "Solving F2L 3 (BL)...\n";
    std::string f2l_3 = solve_F2L_slot(cube, 6, 10, {4, 5, 6}, {8, 9, 10}, {0, 1, 2, 9, 10, 11, 15, 16, 17});
    std::cout << "BL: " << f2l_3 << "\n";

    std::cout << "Solving F2L 4 (BR)...\n";
    std::string f2l_4 = solve_F2L_slot(cube, 7, 11, {4, 5, 6, 7}, {8, 9, 10, 11}, {0, 1, 2, 15, 16, 17, 6, 7, 8});
    std::cout << "BR: " << f2l_4 << "\n";

    std::cout << "Solving OLL...\n";
    std::string oll_sol = solve_OLL(cube);
    std::cout << "OLL: " << oll_sol << "\n";

    std::cout << "Solving PLL...\n";
    std::string pll_sol = solve_PLL(cube);
    std::cout << "PLL: " << pll_sol << "\n";

    std::cout << "\n--- FINAL CFOP SOLUTION ---\n";
    std::cout << cross_sol << f2l_1 << f2l_2 << f2l_3 << f2l_4 << oll_sol << pll_sol << "\n";
    return 0;
}