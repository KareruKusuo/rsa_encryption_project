#include <iostream>
#include <cmath>
#include <vector>
#include <numeric>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

//KeyGeneration

class KeyGeneration {
	
	public:
		unsigned p;
		unsigned q;
		unsigned n;  //p*q
		unsigned phi_n; //(p-1)*(q-1) totient product
		unsigned e; //1<e<phi_n value used for encryption
		unsigned d; //(e*d)%phi_n = 1 value used for decryption
		unsigned gcd(unsigned a, unsigned b);
		//private key p, q, phi_n, d
		//public key e, n
		vector<int> PrimeGenerator();
		void prompter();
		unsigned calculate_n();
		unsigned calculate_phi();
		unsigned calculate_e();
		unsigned calculate_d();
};

class str2dec {
		public:
		string plain_txt;
		unsigned long long modPow(unsigned long long base, unsigned long long exp, unsigned long long mod); 
		vector<unsigned long long> encrypt(const string& text, unsigned e, unsigned n);
		string decrypt(const vector<unsigned long long>& cipher, unsigned d, unsigned n);

};

vector<int> KeyGeneration :: PrimeGenerator() //prime generator algorithm
{
    vector<int> primes;

    for (int i = 100; i <= 1000; i++)
    {
        bool isPrime = true;

        for (int j = 2; j * j <= i; j++)
        {
            if (i % j == 0)
            {
                isPrime = false;
                break;
            }
        }

        if (isPrime)
            primes.push_back(i);
    }

    return primes;
}

void KeyGeneration :: prompter()
{
	vector<int> primes = PrimeGenerator();
	
	p = primes[rand() % primes.size()];

	do {
    	q = primes[rand() % primes.size()];
	} while (q == p);
}

unsigned KeyGeneration :: calculate_n()
{
	n = p * q;
	return n;
}

unsigned KeyGeneration :: calculate_phi()
{
	phi_n = (p-1)*(q-1);
	return phi_n;
}

unsigned KeyGeneration :: calculate_e()
{
	unsigned i = 2;
	while (gcd(i,phi_n) != 1)
		i++;
	e = i;
	
	if (e>= phi_n)
		throw (runtime_error("e is greater than or equal to phi n"));
	
	return e;
}

unsigned KeyGeneration :: calculate_d()
{
	unsigned k = 1;
	
	while (((k*phi_n)+1)%e != 0)
		k++;
	d = ((k*phi_n)+1)/e;
	
	return d;
}

unsigned KeyGeneration :: gcd(unsigned a, unsigned b)
{
    while (b != 0)
    {
        unsigned temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

unsigned long long str2dec :: modPow(unsigned long long base, unsigned long long exp, unsigned long long mod) {
	unsigned long long result = 1;
	base %= mod; 

	while(exp > 0){
		if (exp & 1)
			result = (result * base) % mod;
		base = (base * base) % mod;
		exp >>= 1;
	}
	return result;
}

vector<unsigned long long> str2dec :: encrypt(const string& text, unsigned e, unsigned n) {
    vector<unsigned long long> cipher;
    for (char c : text)
        cipher.push_back(modPow((unsigned char)c, e, n));
    return cipher;
}

string str2dec :: decrypt(const vector<unsigned long long>& cipher, unsigned d, unsigned n) {
    string text;
    for (unsigned long long c : cipher)
        text += (char)modPow(c, d, n);
    return text;
}

int main()
{
	srand(time(nullptr));
	
	KeyGeneration key;
	str2dec str;

	
    key.prompter();
	cout << "p = " << key.p << endl;
    cout << "q = " << key.q << endl;

    cout << "n = " << key.calculate_n() << endl;
    cout << "phi(n) = " << key.calculate_phi() << endl;
    cout << "e = " << key.calculate_e() << endl;
    cout << "d = " << key.calculate_d() << endl;
	cout << "Enter your message: "; 
	getline(cin, str.plain_txt); 

	vector<unsigned long long> cipher = str.encrypt(str.plain_txt, key.e, key.n);
	for (auto c : cipher) {
		cout << c << " ";
	}
		cout << endl;

	cout << "Decrypted: " << str.decrypt(cipher, key.d, key.n) << endl;

    
	return 0;
}