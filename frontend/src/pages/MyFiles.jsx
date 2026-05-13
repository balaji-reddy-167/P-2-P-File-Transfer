import { useEffect, useState } from "react";

export default function MyFiles() {
  const [files, setFiles] = useState([]);

  const fetchFiles = async () => {
    const port = state?.port;
    const res = await fetch(`http://localhost:5000/files?port=${port}`);
    const data = await res.json();
    setFiles(data);
  };

  useEffect(() => {
    fetchFiles();
  }, []);

  return (
    <div style={{ textAlign: "center", marginTop: "100px" }}>
      <h2>My Files</h2>

      <button onClick={fetchFiles}>Refresh</button>

      <ul>
        {files.map((f, i) => (
          <li key={i}>{f}</li>
        ))}
      </ul>
    </div>
  );
}