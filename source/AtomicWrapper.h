#pragma once
#include <atomic>

//La classe std::atomic<T> permet declarar objectes atòmics de qualsevol tipus, igual que std::vector permet declarar vectors de qualsevol tipus.
//En C++, un objecte atòmic pot ser operat concurrentment per diversos threads sense provocar undefined behaviour.

//Més informació:
//https://stackoverflow.com/questions/31978324/what-exactly-is-stdatomic
//https://en.cppreference.com/c/language/atomic

//En el projecte, necessitem declarar un vector de std::atomic<bool>.
//Tanmateix, la classe std::atomic no es pot ni construir per còpia, ni assignar per còpia.
//Això és un requisit per utilitzar una classe com a element de std::vector. Per tant, intentar crear un std::vector<std::atomic<bool>> dóna error.
//Per assignar-ho cal fer una classe Wrapper. En aquest cas, AtomicWrapper inclou la funcionalitat de std::atomic,
//però converteix l'objecte en assignable i construible per còpia.
//La classe AtomicWrapper ha de ser una template, per tal de permetre crear atòmics de qualsevol tipus.
//D'aquesta manera, podem crear un std::vector<AtomicWrapper<bool>> sense problemes.

//La classe AtomicWrapper es basa en:
//https://stackoverflow.com/questions/13193484/how-to-declare-a-vector-of-atomic-in-c

template<typename T>
struct AtomicWrapper
{
	std::atomic<T> _a;

	/// <summary>
	/// Constructor per defecte.
	/// </summary>
	AtomicWrapper() : _a() {}

	/// <summary>
	/// Constructor per còpia, a partir d'un std::atomic.
	/// </summary>
	/// <param name="a"> El std::atomic que es vol copiar per construir el nou objecte.</param>
	AtomicWrapper(const std::atomic<T> &a) : _a(a.load()) {}

	/// <summary>
	/// Constructor per còpia, a partir d'un AtomicWrapper.
	/// </summary>
	/// <param name="other"> L'AtomicWrapper que es vol copiar per construir el nou objecte.</param>
	AtomicWrapper(const AtomicWrapper &other) : _a(other._a.load()) {}
	
	/// <summary>
	/// Operador =. Permet assignar per còpia el valor d'un altre AtomicWrapper.
	/// </summary>
	/// <param name="other">L'altre AtomicWrapper el valor del qual es vol assignar a aquest objecte.</param>
	/// <returns></returns>
	AtomicWrapper &operator=(const AtomicWrapper& other)
	{
		_a.store(other._a.load());
		return *this;
	}
};
