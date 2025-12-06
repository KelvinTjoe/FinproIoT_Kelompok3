const baseResponse = require('../utils/baseResponse.util');
const itemRepository = require('../repositories/item.repository');

exports.getAllItems = async (req, res) => {
    try{
        const items = await itemRepository.getAllItems();
        if(!items){
            return baseResponse(res, false, 404, "No items found", null);
        }
        return baseResponse(res, true, 200, "Items retrieved successfully", items);
    } catch (error) {
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}

exports.getItemById = async (req, res) => {
    try{
        const item = await itemRepository.getItemById(req.params.id);
        if(!item){
            return baseResponse(res, false, 404, "Item not found", null);
        }
        return baseResponse(res, true, 200, "Item retrieved successfully", item);
    } catch (error){
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}

exports.updateQuantity = async (req, res) => {
    try{
        const res = await itemRepository.updateQuantity(req.body);
        if(!res){
            return baseResponse(res, false, 500, "Failed to update item quantity", null);
        }
        return baseResponse(res, true, 200, "Item quantity updated successfully", null);
    } catch (error){
        return baseResponse(res, false, 500, "Internal Server Error", null);
    }
}
