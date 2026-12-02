# RSA Encryption Mini Project (C++)

A small educational implementation of the RSA algorithm in C++. The program generates an RSA key pair from two random primes, encrypts a message typed by the user, and decrypts it again to verify the round trip.

> **Warning:** This is a learning project. The keys are tiny and the scheme has no padding, so it is **not secure** and must not be used to protect real data.

## Features

- Random prime selection (p and q) from the range 100 to 1000
- Computation of n, φ(n), the public exponent e, and the private exponent d
- Character-by-character encryption and decryption using fast modular exponentiation
- Plain C++ with only the standard library, no external dependencies

## How it works

RSA relies on the following steps, all of which appear in the code:

1. Choose two distinct primes `p` and `q`.
2. Compute `n = p × q`.
3. Compute the totient `φ(n) = (p − 1)(q − 1)`.
4. Choose `e` with `1 < e < φ(n)` and `gcd(e, φ(n)) = 1`. The **public key** is `(e, n)`.
5. Find `d` such that `e × d ≡ 1 (mod φ(n))`. The **private key** is `(d, n)`.
6. Encrypt each message value `m` as `c = m^e mod n`.
7. Decrypt each ciphertext value as `m = c^d mod n`.

Each character of the message is converted to its decimal (ASCII) value, encrypted on its own, and stored as a number. The ciphertext is therefore a list of numbers rather than a string.

## Code structure

| Component | Purpose |
|---|---|
| `KeyGeneration` | Class that generates the key pair |
| `PrimeGenerator()` | Returns all primes between 100 and 1000 using trial division |
| `prompter()` | Randomly picks `p` and `q`, ensuring `p ≠ q` |
| `calculate_n()` | Computes `n = p × q` |
| `calculate_phi()` | Computes `φ(n) = (p − 1)(q − 1)` |
| `calculate_e()` | Finds the smallest `e ≥ 2` coprime to `φ(n)` |
| `calculate_d()` | Finds `d` by searching for `k` where `(k·φ(n) + 1)` is divisible by `e` |
| `gcd()` | Euclidean algorithm |
| `str2dec` | Class that handles message encryption and decryption |
| `modPow()` | Modular exponentiation by repeated squaring |
| `encrypt()` | Converts a string to a vector of ciphertext numbers |
| `decrypt()` | Converts a vector of ciphertext numbers back to a string |

## Requirements

- A C++11 (or newer) compiler, such as g++, clang++, or MSVC

## Build and run

```bash
g++ -std=c++11 -o rsa miniprojectprogramming_v2.cpp
./rsa
```

On Windows (MinGW):

```bash
g++ -std=c++11 -o rsa.exe miniprojectprogramming_v2.cpp
rsa.exe
```

## Example output

Values differ on every run because the primes are chosen randomly.

```
p = 563
q = 877
n = 493751
phi(n) = 492313
e = 3
d = 328209
Enter your message: Hello
Encrypted values printed here...
Decrypted: Hello
```

The exact numbers above are illustrative. Run the program to see real values for your own keys.

## Design notes

- **Message size:** Every character value must be smaller than `n`. The smallest possible `n` is 101 × 103 = 10403 and character codes go up to 255, so every single-byte character fits.
- **Overflow safety:** `modPow()` uses `unsigned long long` and reduces modulo `n` at every step. Since `n < 10^6`, intermediate products stay below `10^12`, which fits without overflow.
- **Why `e` is small:** `calculate_e()` takes the first valid value starting at 2. Because `p` and `q` are odd, `φ(n)` is even, so `e = 2` is never valid and the result is usually 3 or 5.

## Limitations

- **Tiny keys:** `n` is at most about one million, so it can be factored instantly. Real RSA uses keys of 2048 bits or more.
- **No padding:** Each character is encrypted independently, so identical characters always produce identical ciphertext. This makes the output a substitution cipher that frequency analysis can break.
- **Small public exponent:** Real implementations typically use `e = 65537`.
- **Weak randomness:** `rand()` is predictable and is not a cryptographic random number generator.
- **Brute-force `d`:** The private exponent is found by linear search. The extended Euclidean algorithm is the proper method and scales to large numbers.
- **Public members:** All class members are public, including values that should be private.

## Possible improvements

- Compute `d` with the extended Euclidean algorithm
- Use `<random>` instead of `rand()`
- Make private key members `private` and expose only the public key
- Add `#include <stdexcept>` for `runtime_error`, and remove the unused `<sstream>` and `<numeric>` headers
- Add a single `generate()` method so the calculation order cannot be mixed up
- Pack multiple characters into one block and use larger primes
- Add input validation and exception handling in `main()`

## License

Add your preferred license here, or state that the project is for educational use only.
