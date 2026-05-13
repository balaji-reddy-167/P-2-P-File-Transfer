import { useState } from "react";
import { useNavigate, useSearchParams } from "react-router-dom";


export default function PortPage() {
    const [port , setPort] = useState("");
    const navigate = useNavigate();

    const start = () => {
        if(!port) return alert("enter port");

        localStorage.setItem("peer_port" , port);
        navigate("/dashboard" , {state : { port }});
    };

    return (
        <div style={{ textAlign: "center", marginTop: "100px" }}>
        <h2>Enter Peer Port</h2>

        <input
            value={port}
            onChange={(e) => setPort(e.target.value)}
            placeholder="5002"
        />

        <br /><br />

        <button onClick={start}>Start</button>
        </div> 
    );
}