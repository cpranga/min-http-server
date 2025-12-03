const std = @import("std");
const Router = @import("router.zig").Router;
const HandlerFn = @import("root.zig").HandlerFn;

pub const Server = struct {
    allocator: std.mem.allocator,
    router: Router,

    pub fn init(allocator: std.mem.Allocator, address: []const u8) Server {
        @panic("unimplemented");
    }

    pub fn addRoute(self: *Server, method: []const u8, path: []const u8, handler: HandlerFn) !void {
        return error.Unimplemented;
    }

    pub fn run(self: *Server) !void {
        return error.Unimplemented;
    }

    pub fn shutdown(self: *Server) void {}
};
