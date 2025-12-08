const db = require("../database/pg.database");
const baseResponse = require("../utils/baseResponse.util");

exports.getAllInCart = async () => {
    try{
        const res = await db.query("SELECT items.id AS id, items.name AS name, items.price AS price, cart.qty AS qty FROM cart JOIN items ON cart.id = items.id");
        if(!res){
            return null;
        }
        return res.rows;
    } catch(error){
        return baseResponse(false, 500, "Error getting item by ID from database ::repository", null);
    }
}

exports.addItemToCart = async (id) => {
    try{
        const data = await db.query("INSERT INTO cart VALUES ($1) ON CONFLICT(id) DO UPDATE SET qty = cart.qty + 1 RETURNING *", [id]);
        const res = await db.query("SELECT items.id AS id, items.name AS name, items.price AS price, cart.qty AS qty FROM cart JOIN items ON cart.id = items.id WHERE cart.id = $1", [data.rows[0].id]);
        if(!res){
            return null;
        }
        return res.rows[0];
    } catch(error){
        return baseResponse(false, 500, "Error getting item by ID from database ::repository", null);
    }
}

exports.payAllCartItems = async () => {
    try{
        var enoughItems = true;
        const beg = await db.query("UPDATE items SET stock = items.stock - cart.qty FROM cart WHERE items.id = cart.id");
        const res = await db.query("DELETE FROM cart RETURNING *");
        if(!res){
            return null;
        }
        res.rows.forEach((i) =>{
            if(i.qty > i.stock) {
                enoughItems = false;
            }
        })
        if(!enoughItems) {
            return {notEnough: true};
        } else {
            return res.rows;
        }
    } catch(error){
        return baseResponse(false, 500, "Error getting item by ID from database ::repository", null);
    }
}

exports.emptyCart = async () => {
    try{
        const res = await db.query("DELETE FROM cart RETURNING *");
        if(!res){
            return null;
        }
        return res.rows;
    } catch(error){
        return baseResponse(false, 500, "Error getting item by ID from database ::repository", null);
    }
}
