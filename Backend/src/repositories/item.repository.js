const db = require("../database/pg.database");
const baseResponse = require("../utils/baseResponse.util");

exports.getAllItems = async () => {
    try{
        const res = await db.query("SELECT * FROM items");
        return res.rows;
    } catch (error) {
        return baseResponse(false, 500, "Error getting item from database ::repository", null);
    }
}

exports.getItemById = async (id) => {
    try{
        const res = await db.query("SELECT * FROM items WHERE id = $1", [id]);  
        if(!res){
            return null;
        }
        return res.rows[0];
    } catch(error){
        return baseResponse(false, 500, "Error getting item by ID from database ::repository", null);
    }
}

exports.updateQuantity = async (data) => {
    try{
        const res = await db.query("UPDATE items SET quantity = $1 WHERE id = $2", [data.quantity, data.id]);
        return res;
    } catch(error){
        return baseResponse(false, 500, "Error updating item quantity in database ::repository", null);
    }
}