#pragma once

struct Protocol {
    bool tcp = false;
    bool udp = false;
    bool icmp = false;
    bool other = false;
};

class Filter {
public:
    Protocol pr;

    bool checkFltr() {

    }
};