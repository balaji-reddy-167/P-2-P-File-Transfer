import { useState } from "react";
import { useLocation } from "react-router-dom";

export default function Tracker() {
  const [file, setFile] = useState("");
  const [msg, setMsg] = useState("");
  const [list, setList] = useState([]);

  const { state } = useLocation();
  const port = state?.port;


  const handleRegister = async () => {
    if (!file) return setMsg("Enter filename");

    const res = await fetch("http://localhost:5000/register", {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ filename: file, port }),
    });

    const data = await res.json();
    setMsg(data.msg);
  };

  const handleSearch = async () => {
    if (!file) return setMsg("Enter filename");

    setMsg("Searching...");

    const res = await fetch("http://localhost:5000/search", {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ filename: file }),
    });

    const data = await res.json();

    const raw = data.peers;
    console.log("RAW from tracker:", raw);

    if (!raw || raw.trim() === "") {
      setMsg("No peers found");
      return;
    }

    const peerList = raw.trim().split(" ");
    let peer = peerList[0];

    if (peer.split(":").length > 2) {
      const parts = peer.split(":");
      peer = parts[0] + ":" + parts[parts.length - 1];
    }

    console.log("FINAL peer:", peer);

    if (!peer.includes(":")) {
      setMsg("Invalid peer");
      return;
    }


    setMsg("Downloading...");

    const res2 = await fetch("http://localhost:5000/download", {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ filename: file, peer, port }),
    });

    const data2 = await res2.json();
    setMsg(data2.msg);
  };

  const fetchList = async () => {
    const res = await fetch("http://localhost:5000/list");
    const data = await res.json();
    setList(data);
  };
  return (
    <div style={{ textAlign: "center", marginTop: "100px" }}>
      <h2>Tracker</h2>

      <input
        value={file}
        onChange={(e) => setFile(e.target.value)}
        placeholder="file1.txt"
      />

      <br /><br />

      <button onClick={handleRegister}>Register</button>
      <button onClick={handleSearch}>Search & Download</button>

      <p>{msg}</p>
      <br /><br />
      <table border="1" style={{ margin: "20px auto" }}>
        <thead>
          <tr>
            <th>File</th>
            <th>Peer</th>
          </tr>
        </thead>
        <tbody>
          {list.map((item, index) => (
            <tr key={index}>
              <td>{item.file}</td>
              <td>{item.peer}</td>
            </tr>
          ))}
        </tbody>
      </table>


    </div>
  );
}