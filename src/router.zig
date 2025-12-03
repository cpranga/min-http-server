const HandlerFn = @import("root.zig").HandlerFn;
pub const Route = struct { method: []const u8, path: []const u8, handler: HandlerFn };

pub const Router = struct {
    pub fn add(self: *Router, route: Route) !void {
        return error.Unimplemented;
    }
    pub fn match(self: *Router, method: []const u8, path: []const u8) ?HandlerFn {
        return null;
    }
};
