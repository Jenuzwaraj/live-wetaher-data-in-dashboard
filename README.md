# 🌐 FastAPI IoT Data Server (with MongoDB Integration)

> 🚀 **Run your server externally using this command:**  
```bash
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```
This makes your FastAPI server accessible to other devices (like ESP32) on the same Wi-Fi or hotspot network.

---

## 📘 Overview

This project provides a RESTful API built with **FastAPI** for collecting IoT sensor data (from ESP32 or similar devices) and storing it in **MongoDB**.  
It includes endpoints to **update sensor readings** and **retrieve stored data** for visualization or analysis.

---

## ⚙️ 1. Setup Virtual Environment

### **Create a Virtual Environment**
```bash
python -m venv .venv
```

### **Activate It**
```bash
.venv\Scripts\activate
```

---

## 📦 2. Install Required Packages
Once the virtual environment is active, install all dependencies:

```bash
pip install fastapi uvicorn pymongo python-dotenv
```

---

## 🗄️ 3. MongoDB Setup (Local Installation)

### **Step 1: Install MongoDB**
1. Go to [MongoDB Download Center](https://www.mongodb.com/try/download/community)
2. Download and install **MongoDB Community Server**
3. During installation, make sure to check:
   - ✅ “Run MongoDB as a Service”  
   - ✅ “Install MongoDB Compass” (optional GUI client)

---

### **Step 2: Start MongoDB Service**
MongoDB usually runs automatically as a background service after installation.  
To verify or start it manually:
```bash
net start MongoDB
```

---

### **Step 3: Connect Using MongoDB Compass**
1. Open **MongoDB Compass**
2. Use the default local connection string:
   ```
   mongodb://localhost:27017/
   ```
3. Click **Connect** and you’ll see your databases and collections.

---

### **Step 4: Configure MongoDB in FastAPI**
Create a `.env` file inside your FastAPI directory with the following content:
```bash
MONGO_URL = "mongodb://localhost:27017"
MONGO_DB_NAME = "iot_data"
```

This connects your FastAPI app to the local MongoDB instance.

---

## 🚀 4. Running the FastAPI Server

### **Local Access (for testing on your system only)**
```bash
uvicorn main:app --reload
```
Access Swagger UI here:  
👉 [http://127.0.0.1:8000/docs](http://127.0.0.1:8000/docs)

---

### **External Access (for ESP32 or other devices)**
```bash
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

This makes your API reachable from other devices on your network.  
To find your system IP:
```bash
ipconfig
```
Then open from another device:  
👉 `http://192.168.x.x:8000/docs`

---

## 🔌 5. Endpoints Overview

| Endpoint | Method | Description | Who Uses It |
|-----------|---------|-------------|--------------|
| `/update` | POST | Receives sensor data and stores it in MongoDB | ESP32 / Swagger UI |
| `/data` | GET | Fetches stored sensor data | Browser / Swagger UI |
| `/` | GET | Returns a simple “Server Running” message | Browser / Swagger UI |

---

## 📊 6. Example JSON Payload

```json
{
  "device_id": "899238923882",
  "created_at": "2025-10-25T10:00:00Z",
  "updated_at": "2025-10-25T10:05:00Z",
  "sensor": [
    {
      "sensor_id": "99129281",
      "sensor_name": "soil moisture 1",
      "value": 23,
      "created_at": "2025-10-25T10:00:00Z",
      "updated_at": "2025-10-25T10:05:00Z"
    },
    {
      "sensor_id": "99129221",
      "sensor_name": "soil moisture 2",
      "value": 22,
      "created_at": "2025-10-25T10:00:00Z",
      "updated_at": "2025-10-25T10:05:00Z"
    },
    {
      "sensor_id": "99129281",
      "sensor_name": "temperature sensor",
      "value": 23,
      "created_at": "2025-10-25T10:00:00Z",
      "updated_at": "2025-10-25T10:05:00Z"
    }
  ]
}
```

---

## ⚡ 7. Troubleshooting

| Issue | Possible Fix |
|-------|---------------|
| `'uvicorn' is not recognized` | Activate virtual environment using `.venv\Scripts\activate` |
| MongoDB connection error | Ensure MongoDB is running: `net start MongoDB` |
| ESP not connecting | Use your LAN IP (`http://192.168.x.x:8000/update`) instead of localhost |
| `404 Not Found` | Check that your ESP code sends data to `/update` endpoint |
| No data in MongoDB | Verify `.env` file is correctly configured |

---

## 💡 Notes
- Always activate your virtual environment before running commands.
- Make sure both your **ESP32** and **laptop** are on the same Wi-Fi or hotspot network.
- Use **Swagger UI** to test endpoints before connecting hardware.
