const express = require("express");
const cors = require("cors");
const net = require("net");
const fs = require("fs");


const app = express();
app.use(cors());
app.use(express.json());

const TRACKER_PORT = 8080;
const TRACKER_HOST = "127.0.0.1";


app.post("/register" , (req,res) => {
    const {filename , port } = req.body;

    const client = new net.Socket();

    client.connect(TRACKER_PORT , TRACKER_HOST , () => {
        const msg = `REGISTER ${filename} 127.0.0.1:${port}`;
        client.write(msg); 
    });

    client.on("data", (data) => {
        res.json({ msg: data.toString() });
        client.destroy();
    });   
});

app.post("/search", (req, res) => {
  const { filename } = req.body;

  const client = new net.Socket();

  client.connect(TRACKER_PORT, TRACKER_HOST, () => {
    client.write(`SEARCH ${filename}`);
  });

  client.on("data", (data) => {
    res.json({ peers: data.toString() });
    client.destroy();
  });
});

app.post("/download", async (req, res) => {
  try {
    let { filename, peer } = req.body;

console.log("RAW peer:", peer);


peer = peer.trim();


peer = peer.split(" ")[0];

console.log("AFTER CLEAN:", peer);


const parts = peer.split(":");

if (parts.length !== 2) {
  console.log("BAD PEER:", peer);
  return res.json({ msg: "Invalid peer format" });
}

const ip = parts[0];
const port = parseInt(parts[1]);

console.log("Connecting to:", ip, port);

    if (isNaN(port)) {
      return res.json({ msg: "Invalid port" });
    }

    const CHUNK_SIZE = 1000;

    let fileSize = await new Promise((resolve, reject) => {
      const client = new net.Socket();

      client.connect(port, ip, () => {
        client.write(`SIZE ${filename}`);
      });

      client.on("data", (data) => {
        const size = parseInt(data.toString());
        if (isNaN(size)) reject("Invalid SIZE response");
        else resolve(size);
        client.destroy();
      });

      client.on("error", reject);
    });

    const myPort = req.body.port;

    const folder = myPort === "5001" ? "peer1" : "peer2";

    const filePath = `../${folder}/files/${filename}`;
    const file = fs.createWriteStream(filePath);

    for (let start = 0; start < fileSize; start += CHUNK_SIZE) {
      const end = Math.min(start + CHUNK_SIZE - 1, fileSize - 1);

      await new Promise((resolve, reject) => {
        const client = new net.Socket();

        client.connect(port, ip, () => {
          client.write(`GET ${filename} ${start} ${end}`);
        });

        client.on("data", (data) => {
          file.write(data);
        });

        client.on("close", resolve);
        client.on("error", reject);
      });
    }

    file.end();

    res.json({ msg: "Download complete" });

  } catch (err) {
    console.error("Download error:", err);
    res.json({ msg: "Download failed" });
  }
});

app.get("/files", (req, res) => {
  const port  = req.query.port;

  if(!port) return res.json([]);

  const dir = `../peer${port === "5001" ? "1" : "2"}/files`;

  if (!fs.existsSync(dir)) return res.json([]);

  const files = fs.readdirSync(dir);
  res.json(files);
});

app.listen(5000, () => {
  console.log("Backend running on port 5000");
});

app.get("/list", (req, res) => {
  const client = new net.Socket();

  let dataBuffer = "";

  client.connect(8080, "127.0.0.1", () => {
    client.write("LIST");
  });

  client.on("data", (data) => {
    dataBuffer += data.toString();
  });

  client.on("close", () => {
    if (dataBuffer === "EMPTY") {
      return res.json([]);
    }

    const lines = dataBuffer.trim().split("\n");

    const result = lines.map(line => {
      const [file, peer] = line.split(" ");
      return { file, peer };
    });

    res.json(result);
  });

  client.on("error", (err) => {
    console.error(err);
    res.json([]);
  });
});