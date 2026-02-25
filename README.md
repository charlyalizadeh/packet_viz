# Packet vizualiser

Utility to see information (AS, localisation) the received TCP/IPv4 packets on a Linux machine are from.
It uses:
- Socket (thanks to [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/))
- MaxMind for the GeoIP database

TODO:
- Detection if MaxMind CSVs need to be downloaded again
- Add other ressource for GeoIP data
- A nice GUI (using raylib)
- Same process for outgoing packet

The code is formated using `clang-format` with the following config: 
```
BasedOnStyle: LLVM
IndentWidth: 4
SpaceBeforeParens: Never
```
