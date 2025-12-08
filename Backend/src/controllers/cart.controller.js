const baseResponse = require('../utils/baseResponse.util');
const cartRepository = require('../repositories/cart.repository');

exports.getAllInCart = async (req, res) => {
    try{
        const carts = await cartRepository.getAllInCart();
        if(!carts){
            return baseResponse(res, false, 404, "No carts found", null);
        }
        return baseResponse(res, true, 200, "Carts retrieved successfully", carts);
    } catch (error) {
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}

exports.addItemToCart = async (req, res) => {
    try{
        const carts = await cartRepository.addItemToCart(req.params.id);
        if(!carts){
            return baseResponse(res, false, 404, "No carts found", null);
        }
        return baseResponse(res, true, 200, "Carts retrieved successfully", carts);
    } catch (error) {
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}

exports.emptyCart = async (req, res) => {
    try{
        const carts = await cartRepository.emptyCart();
        if(!carts){
            return baseResponse(res, false, 404, "No carts found", null);
        }
        return baseResponse(res, true, 200, "Carts deleted successfully", carts);
    } catch (error) {
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}