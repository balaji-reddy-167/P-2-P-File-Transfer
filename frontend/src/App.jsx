import { BrowserRouter, Routes, Route } from "react-router-dom";

import PortPage from "./pages/PortPage";
import Dashboard from "./pages/Dashboard";
import Tracker from "./pages/Tracker";
import MyFiles from "./pages/MyFiles";

function App() {
  return (
    <BrowserRouter>
      <Routes>
        <Route path="/" element={<PortPage />} />
        <Route path="/dashboard" element={<Dashboard />} />
        <Route path="/tracker" element={<Tracker />} />
        <Route path="/files" element={<MyFiles />} />
      </Routes>
    </BrowserRouter>
  );
}

export default App;