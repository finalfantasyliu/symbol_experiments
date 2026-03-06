#pragma once

#include <list>
#include <assert.h>
#include <memory>

template<class Impl, class T, class TInt>
class CSingletonHelper;

struct CSingletonManager;

template<class Interface>
class ISingleton
{
public:
    static Interface& GetInstance();
};

template<class Impl, class Interface = Impl>
using CSingleton = CSingletonHelper<Impl, Interface, Interface>;

template<class Impl, class Interface>
using CSingletonWithInterface = CSingleton<Impl, Interface>;

template<class Impl, class Interface>
using CPolymorphicSingleton = CSingletonHelper<Impl, Impl, Interface>;

// Base class for all singletons
class IMockableSingletonPtr
{
public:
    virtual void Delete() = 0;
};

// Global singleton manager
struct CSingletonManager
{
    CSingletonManager() {
        std::cout << "[CONSTRUCTOR] CSingletonManager constructed at: " << this << std::endl;
    }

    ~CSingletonManager()
    {
        std::cout << "[DESTRUCTOR] CSingletonManager destructed at: " << this << std::endl;
    }

    // Helper functions used to leak and unleak singletons
    bool LeakSingleton(bool bSetFlag = false, bool bFlagValue = false) const
    {
        static bool bGlobalLeakSingletonsFlag = false;

        if (bSetFlag)
            bGlobalLeakSingletonsFlag = bFlagValue;

        return bGlobalLeakSingletonsFlag;
    }

    static CSingletonManager& GetInstance()
    {
        // Function local static here used, even on winxp compatible builds
        // Function local statics are safe to use on winxp, as long as they are initialized in a thread-safe manner (and there is no other bug in the compiler).
        // On winxp compatible builds, the client must call INIT_SINGLETON_MANAGER() where statics are initialized so it will be constructed when the module is loaded.
        // Since there is only one thread loading the module, we can safely initialize the singleton manager.
        std::cout << "[STATIC METHOD] CSingletonManager::GetInstance() called" << std::endl;
        static CSingletonManager singletonManager;
        std::cout << "[STATIC INIT] CSingletonManager static instance at: " << &singletonManager << std::endl;
        return singletonManager;
    }
};

// Used in CMockableSingletonPtr
template<class T, class TInt>
void default_delete(TInt *p) throw()
{
    delete static_cast<T*>(p);
}

// This is where most of the magic happens.
// This class will always hold the singleton instance in a std::unique_ptr.
// However, the singleton instance is accessed by a static pointer which is initially set to the pointer managed by the unique pointer.
// In unit tests, this static pointer can be swapped to point to a mocked implementation of the singleton instance.
// After the unit test, the static pointer should be swapped back to point to the original singleton instance.
template <class T, class TInt = T>
class CMockableSingletonPtr : public IMockableSingletonPtr
{
public:
    // Use template metafunctions to pick the correct constructor at compile time.
    // In this case, the compiler will only use this constructor if Impl inherits from TInt
    template<typename Impl, typename std::enable_if<std::is_base_of<TInt, Impl>::value, int>::type = 0>
    CMockableSingletonPtr(Impl* p) : m_spSingletonPtr(p, default_delete<Impl, TInt>)
    {
        std::cout << "[CONSTRUCTOR] CMockableSingletonPtr<" << typeid(T).name() << ", " << typeid(TInt).name() 
                  << "> constructed at: " << this << ", managing object: " << p << std::endl;
        assert(GetRefToSingletonPtr() == NULL);
        GetRefToSingletonPtr() = m_spSingletonPtr.get();
        std::cout << "[STATIC INIT] CMockableSingletonPtr static pointer set to: " << GetRefToSingletonPtr() << std::endl;
    }

    virtual ~CMockableSingletonPtr()
    {
        std::cout << "[DESTRUCTOR] CMockableSingletonPtr<" << typeid(T).name() << ", " << typeid(TInt).name() 
                  << "> destructed at: " << this << ", managed object: " << m_spSingletonPtr.get() << std::endl;
        if (CSingletonManager::GetInstance().LeakSingleton()) {
            std::cout << "[LEAK MODE] Releasing unique_ptr ownership (leak mode enabled)" << std::endl;
            m_spSingletonPtr.release(); // unique_ptr will "release" the ownership of the pointer.
        } else {
            std::cout << "[NORMAL MODE] unique_ptr will delete managed object normally" << std::endl;
        }
    }

    // Return reference to the singleton pointer. In production, the pointer value will only change once when the singleton is being initialized.
    // In unit tests, the pointer value will be changed to point to mocked implementations.
    static TInt*& GetRefToSingletonPtr()
    {
        // This function local static is guaranteed to be initialized in a thread safe way in CSingletonHelper::GetInstance()
        static TInt* pSingletonPtr = NULL;
        std::cout << "[STATIC ACCESS] CMockableSingletonPtr<" << typeid(T).name() << ", " << typeid(TInt).name() 
                  << ">::GetRefToSingletonPtr() - static var at: " << &pSingletonPtr 
                  << ", value: " << pSingletonPtr << std::endl;
        return pSingletonPtr;
    }

    virtual void Delete()
    {
        GetRefToSingletonPtr() = NULL;
        delete this;
    }

private:
    CMockableSingletonPtr(const CMockableSingletonPtr& rhs); // forbid copy constructor
    CMockableSingletonPtr& operator=(const CMockableSingletonPtr& rhs); // forbid assignment construction

    std::unique_ptr<TInt, void(*)(TInt*)> m_spSingletonPtr;
};

// Templated class for singletons. All types of singletons share this implementation
template<class Impl, class T = Impl, class TInt = T>
class CSingletonHelper
{
public:
    CSingletonHelper() {}
    virtual ~CSingletonHelper() {}

    static TInt& GetInstance()
    {
        std::cout << "[STATIC METHOD] CSingletonHelper<" << typeid(Impl).name() << ", " << typeid(T).name() 
                  << ", " << typeid(TInt).name() << ">::GetInstance() called" << std::endl;
        static CMockableSingletonPtr<T, TInt> instance{ new Impl() };
        std::cout << "[STATIC INIT] CSingletonHelper static CMockableSingletonPtr at: " << &instance << std::endl;
        
        TInt* ptr = CMockableSingletonPtr<T, TInt>::GetRefToSingletonPtr();
        std::cout << "[STATIC RETURN] CSingletonHelper::GetInstance() returning reference to object at: " << ptr << std::endl;
        return *ptr;
    }

private:
    CSingletonHelper(const CSingletonHelper& rhs); // forbid copy constructor
    CSingletonHelper& operator=(const CSingletonHelper& rhs); // forbid assignment construction
};

