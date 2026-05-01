import net from "net";
import fs from "fs";
const stdin = process.openStdin();
const stdout = process.stdout;

const SOCKET_PATH = "/tmp/server.sock";

if (fs.existsSync(SOCKET_PATH)) {
  fs.unlinkSync(SOCKET_PATH);
}

const clients = new Set();

const server = net.createServer((socket) => {
  clients.add(socket);
  console.log("C++ connected", "Total clients", clients.size);

  socket.on("data", (d) => {
    console.log("From C++:", d.toString());
  });

  socket.on("close", () => clients.delete(socket));
});

stdin.on("data", (d) => {
  stdout.write("> ");
  for (const s of clients) {
    s.write(d);
  }
});

server.listen(SOCKET_PATH, () => {
  console.log("Listening on", SOCKET_PATH);
  stdout.write("> ");
});
