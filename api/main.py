from fastapi import FastAPI
from pydantic import BaseModel
from typing import List
from pymongo import MongoClient
from datetime import datetime

# Connect to MongoDB (default localhost)
client = MongoClient("mongodb://localhost:27017/")
db = client["iot"]
collection = db["devices"]

app = FastAPI()

# Pydantic models for request validation
class SensorData(BaseModel):
    sensor_id: str
    sensor_name: str
    value: float
    created_at: str
    updated_at: str

class DeviceData(BaseModel):
    device_id: str
    created_at: str
    updated_at: str
    sensor: List[SensorData]

@app.get("/")
def home():
    return {"message": "FastAPI IoT Server is Running"}

@app.post("/update")
def update_data(data: DeviceData):
    # Convert Pydantic model to dictionary
    data_dict = data.dict()
    data_dict["inserted_at"] = datetime.utcnow()

    # Insert into MongoDB
    collection.insert_one(data_dict)
    return {"status": "data received"}


@app.get("/data")
def get_data():
    all_data = list(collection.find({}, {"_id": 0}))
    return all_data
