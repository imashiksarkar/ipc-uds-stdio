# uds

To install dependencies:

```bash
bun install
```

To run unix domain socket:

```bash
bun run uds.ts // keep the server running

clear && g++ ./uds.cpp -o uds && ./uds
```

the stdio is open for both. write a message to the stdio and it will be sent to the C++ process and vice versa.

---
To run stdio:
```bash
clear && g++ ./stdio.cpp -o stdio && ./stdio
```

the cpp will run the js and establish a duplex connection to the stdio.