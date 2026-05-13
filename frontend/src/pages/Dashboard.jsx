import { useNavigate , useLocation } from "react-router-dom";

export default function Dashboard() {
  const navigate = useNavigate();
  const { state } = useLocation();

  const port = state?.port;

  return (
    <div style={{ textAlign: "center", marginTop: "100px" }}>
      <h2>Dashboard</h2>

      <h3>Peer running on port: {port}</h3>

      <button onClick={() => navigate("/tracker", { state: { port } })}>
        Tracker
      </button>

      <br /><br />

      <button onClick={() => navigate("/files", { state: { port } })}>
        My Files
      </button>
    </div>
  );
}