import random

def read_int(prompt, min_val=None):
    while True:
        try:
            v = int(input(prompt))
            if min_val is not None and v < min_val:
                print(f"Introduce un número >= {min_val}.")
                continue
            return v
        except ValueError:
            print("Entrada inválida, inténtalo otra vez.")

def create_matrix(rows, cols, manual=True):
    mat = [[0]*cols for _ in range(rows)]
    if manual:
        print(f"Introduce los {rows*cols} valores (fila por fila):")
        for i in range(rows):
            for j in range(cols):
                mat[i][j] = read_int(f"  [{i},{j}]: ")
    else:
        for i in range(rows):
            for j in range(cols):
                mat[i][j] = random.randint(0, 100)
    return mat

def print_matrix(mat):
    if not mat:
        print("(matriz vacía)")
        return
    for row in mat:
        print("  ", " ".join(f"{x:5}" for x in row))

def add_matrices(A, B):
    if not A or not B or len(A)!=len(B) or len(A[0])!=len(B[0]):
        print("Suma no compatible.")
        return None
    n, m = len(A), len(A[0])
    C = [[A[i][j] + B[i][j] for j in range(m)] for i in range(n)]
    return C

def transpose_matrix(A):
    if not A: return []
    n, m = len(A), len(A[0])
    T = [[A[i][j] for i in range(n)] for j in range(m)]
    return T

def multiply_matrices(A, B):
    if not A or not B: 
        print("Matriz vacia.")
        return None
    n, p = len(A), len(A[0])
    if p != len(B):
        print("Multiplicacion no aceptada.")
        return None
    m = len(B[0])
    C = [[0]*m for _ in range(n)]
    for i in range(n):
        for j in range(m):
            s = 0
            for k in range(p):
                s += A[i][k] * B[k][j]
            C[i][j] = s
    return C

def search_in_matrix(A, value):
    pos = []
    for i,row in enumerate(A):
        for j,val in enumerate(row):
            if val == value:
                pos.append((i,j))
    return pos

def count_words(s):
    words = s.split()
    return len(words)

def sort_letters(s):
    cleaned = "".join(ch for ch in s if ch != " ")
    sorted_chars = sorted(cleaned, key=lambda c: c.lower())
    return "".join(sorted_chars)

def detect_substring(s, sub):
    return sub.lower() in s.lower()

def is_palindrome(s):
    normalized = "".join(ch.lower() for ch in s if ch != " ")
    return normalized == normalized[::-1]

def ask_fill_mode():
    while True:
        r = input("¿quieres llenarlo manualmente (1) o aleatorio (2)? eloge 1 o 2: ").strip().lower()
        if r in ("m","a"):
            return r == "m"

def main_menu():
    while True:
        print("\n MENÚ PROYECTO II ¡ Hola ! ¿que te gustaria hacer hoy? ")
        print("1 Sumar dos matrices")
        print("2 obtener la transpuesta de una matriz")
        print("3 Multiplicar matrices")
        print("4 Buscar un número en una matriz")
        print("5 Contemos Juntos palabras de cadena")
        print("6 Ordenar letras de cadena")
        print("7 Detectar una subcadena")
        print("8 Verificar palíndromo")
        print("0 Salir :(")
        opt = read_int("porfa eliga una opción: ")
        
        if opt == 0:
            print("me costo mucho hacer este programa como para que te salgas, tenga un buen dia")
            break
        
        if opt == 1:
            n = read_int("Filas n: ", 1)
            m = read_int("Columnas m: ", 1)
            print("Matriz A:")
            A = create_matrix(n,m, ask_fill_mode())
            print("Matriz B:")
            B = create_matrix(n,m, ask_fill_mode())
            print("Matriz A:")
            print_matrix(A)
            print("Matriz B:")
            print_matrix(B)
            C = add_matrices(A,B)
            if C is not None:
                print("Resultado A + B:")
                print_matrix(C)
        
        elif opt == 2:
            n = read_int("Filas n: ", 1)
            m = read_int("Columnas m: ", 1)
            A = create_matrix(n,m, ask_fill_mode())
            print("Matriz A:")
            print_matrix(A)
            T = transpose_matrix(A)
            print("Transpuesta:")
            print_matrix(T)
        
        elif opt == 3:
            print("Matriz A (n x p):")
            n = read_int("Filas n: ", 1)
            p = read_int("Columnas p: ", 1)
            A = create_matrix(n,p, ask_fill_mode())
            print("Matriz B (p x m):")
            p2 = read_int("Filas (de B) p: ", 1)
            if p2 != p:
                print("Para multiplicar, las columnas de A deben igualar las filas de B. Ajustando p2 a p.")
                p2 = p
            m = read_int("Columnas m: ", 1)
            B = create_matrix(p,m, ask_fill_mode())
            print("A:")
            print_matrix(A)
            print("B:")
            print_matrix(B)
            C = multiply_matrices(A,B)
            if C is not None:
                print("Resultado A * B:")
                print_matrix(C)
        
        elif opt == 4:
            n = read_int("Filas n: ", 1)
            m = read_int("Columnas m: ", 1)
            A = create_matrix(n,m, ask_fill_mode())
            print_matrix(A)
            val = read_int("Número a buscar: ")
            positions = search_in_matrix(A, val)
            if positions:
                print(f"Encontrado en {len(positions)} posición(es): {positions}")
            else:
                print("numero no encontrado.")
        
        elif opt == 5:
            s = input("Introduce la frase: ")
            print("Palabras:", count_words(s))
        
        elif opt == 6:
            s = input("Introduce la cadena: ")
            sorted_s = sort_letters(s)
            print("Cadena ordenada (sin espacios):", sorted_s)
        
        elif opt == 7:
            s = input("Cadena principal: ")
            sub = input("Subcadena a buscar: ")
            print("Subcadena encontrada?" , detect_substring(s, sub))
        
        elif opt == 8:
            s = input("Introduce la cadena: ")
            if is_palindrome(s):
                print("Es palíndromo (ignorando mayúsculas y espacios).")
            else:
                print("No es palíndromo.")
        
        else:
            print("Opción no válida.")

if __name__ == "__main__":
    main_menu()