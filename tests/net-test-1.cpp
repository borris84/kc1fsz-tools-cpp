#include <sys/socket.h>
#include <netinet/in.h>

#include <iostream>
#include <cassert>
#include <cstring>

#include "kc1fsz-tools/NetUtils.h"

using namespace std;
using namespace kc1fsz;

static void net_test_1() {
    const char* params0 = "a=1&b=2%202++4%21";
    char value[32];
    assert(extractQueryParam(params0, "a", value, sizeof(value)) == 0);
    assert(strcmp(value, "1") == 0);
    assert(extractQueryParam(params0, "c", value, sizeof(value)) == -1);
    assert(extractQueryParam(params0, "b", value, sizeof(value)) == 0);
    assert(strcmp(value, "2 2  4!") == 0);
}

static void net_test_2() {
    sockaddr_storage addr;
    char addrStr[64];

    assert(parseIPAddrAndPort("[fe80::987e:49de:e95d:90e]:99", addr) == 0);
    // Convert back to get address
    formatIPAddr((const sockaddr&)addr, addrStr, 64);
    assert(strcmp(addrStr, "fe80::987e:49de:e95d:90e") == 0);
    assert(getIPPort((const sockaddr&)addr) == 99);

    assert(parseIPAddrAndPort("10.11.12.13:99", addr) == 0);
    formatIPAddr((const sockaddr&)addr, addrStr, 64);
    assert(strcmp(addrStr, "10.11.12.13") == 0);
    assert(getIPPort((const sockaddr&)addr) == 99);

    assert(parseIPAddrAndPort("10.11.12.13:01234567", addr) == -2);
}

static void net_test_3() {
    sockaddr_storage a, b;

    // IPv4
    assert(parseIPAddrAndPort("10.11.12.13:99", a) == 0);
    assert(parseIPAddrAndPort("10.11.12.13:100", b) == 0);
    assert(equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
    assert(!equalIPAddrAndPort((const sockaddr&)a, (const sockaddr&)b));
    assert(parseIPAddrAndPort("10.11.12.14:99", b) == 0);
    assert(!equalIPAddr((const sockaddr&)a, (const sockaddr&)b));

    // IPv6: addresses that differ only after a zero byte. The comparison 
    // used to be a string compare, which stopped at the first zero byte
    // (and so called these equal).
    assert(parseIPAddrAndPort("[fe80::1]:99", a) == 0);
    assert(parseIPAddrAndPort("[fe80::2]:99", b) == 0);
    assert(!equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
    assert(!equalIPAddrAndPort((const sockaddr&)a, (const sockaddr&)b));
    assert(parseIPAddrAndPort("[2001:db8::1]:99", a) == 0);
    assert(parseIPAddrAndPort("[2001:db8:0:0:0:0:0:2]:99", b) == 0);
    assert(!equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
    // Differs in the first byte
    assert(parseIPAddrAndPort("[::1]:99", a) == 0);
    assert(parseIPAddrAndPort("[fe80::1]:99", b) == 0);
    assert(!equalIPAddr((const sockaddr&)a, (const sockaddr&)b));

    // Same address, ports matter only for equalIPAddrAndPort()
    assert(parseIPAddrAndPort("[fe80::987e:49de:e95d:90e]:99", a) == 0);
    assert(parseIPAddrAndPort("[fe80::987e:49de:e95d:90e]:99", b) == 0);
    assert(equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
    assert(equalIPAddrAndPort((const sockaddr&)a, (const sockaddr&)b));
    assert(parseIPAddrAndPort("[fe80::987e:49de:e95d:90e]:100", b) == 0);
    assert(equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
    assert(!equalIPAddrAndPort((const sockaddr&)a, (const sockaddr&)b));

    // Different families are never equal
    assert(parseIPAddrAndPort("10.11.12.13:99", b) == 0);
    assert(!equalIPAddr((const sockaddr&)a, (const sockaddr&)b));
}

int main(int,const char**) {
    net_test_1();
    net_test_2();
    net_test_3();
    cout << "All net tests passed" << endl;
}

