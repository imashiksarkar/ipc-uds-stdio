process.stdin.on("data", (data) => {
  if (data.toString().trim() === "pong") {
    process.stdout.write("ponging...thanks!");
    return
  }

  process.stdout.write("processed: " + data.toString().trim().toUpperCase());
});

let i = 1;
setInterval(() => {
  process.stdout.write(`ping - ${i++}\n`);
}, 1000);
